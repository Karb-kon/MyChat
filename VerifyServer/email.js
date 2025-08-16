const nodemailer = require('nodemailer');
const config_module = require("./config")

/**
 * 创建发送邮件的代理
 */
let transport = nodemailer.createTransport({
    host: 'smtp.163.com',
    port: 465,
    secure: true,
    auth: {
        user: config_module.email_user, // 发送方邮箱地址
        pass: config_module.email_pass // 邮箱授权码或者密码
    }
});
/**
 * 发送邮件的函数
 * @param {*} mailOptions_ 发送邮件的参数
 * @returns 
 */
function SendMail(mailOptions) {
    return new Promise((resolve, reject) => {
        // 添加参数校验
        if (!mailOptions?.to || !mailOptions.subject) {
            reject(new Error("Invalid mail options"))
            return
        }

        transport.sendMail({
            from: `"验证码服务" <${config_module.email_user}>`,
            ...mailOptions
        }, (error, info) => {
            if (error) {
                console.error("邮件发送失败:", error)
                reject(error)
            } else {
                console.log(`邮件已发送至 ${mailOptions.to}，消息ID: ${info.messageId}`)
                resolve(info)
            }
        })
    })
}

module.exports.SendMail = SendMail
# Apac1Transit Currency

Underwriting authority limits apply to the apac1transit currency; amounts above the limit go to a referral queue.
The apac1transit currency is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| currency no | str | 12 |
| transit ref | str | 12 |
| expiry date | date | 8 |
| tax amount | dec | 13 |
| quantity | int | 9 |
| status code | code | 3 |
| surveyor ref | str | 12 |
| broker ref | str | 14 |
| approved flag | bool | 1 |
| cancelled flag | bool | 1 |
| remarks | str | 120 |

Owner: Finance team.

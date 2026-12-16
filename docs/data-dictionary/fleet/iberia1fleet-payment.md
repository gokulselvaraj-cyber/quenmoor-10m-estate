# Iberia1Fleet Payment

Underwriting authority limits apply to the iberia1fleet payment; amounts above the limit go to a referral queue.
The nightly batch picks up open iberia1fleet payment records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| fleet ref | str | 12 |
| net amount | dec | 15 |
| reserve amount | dec | 15 |
| created ts | ts | 26 |
| sum insured | dec | 15 |
| effective date | date | 8 |
| approved flag | bool | 1 |
| gross weight kg | dec | 11 |
| cargo class | code | 4 |
| quantity | int | 9 |
| voyage ref | str | 16 |
| settlement date | date | 8 |

Owner: Finance team.

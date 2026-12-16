# Apac1Broker Incident

Underwriting authority limits apply to the apac1broker incident; amounts above the limit go to a referral queue.
The apac1broker incident is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| broker ref | str | 10 |
| net amount | dec | 15 |
| gross weight kg | dec | 11 |
| currency code | code | 3 |
| line count | int | 5 |
| voyage ref | str | 16 |
| created by | str | 12 |
| sum insured | dec | 15 |

Owner: Finance team.

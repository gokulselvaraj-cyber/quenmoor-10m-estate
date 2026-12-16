# Apac1Liability Bordereau

Underwriting authority limits apply to the apac1liability bordereau; amounts above the limit go to a referral queue.
The nightly batch picks up open apac1liability bordereau records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| liability ref | str | 12 |
| quantity | int | 9 |
| status code | code | 3 |
| peril code | code | 4 |
| broker ref | str | 14 |
| port of loading | str | 5 |
| vessel name | str | 40 |
| settlement date | date | 8 |
| tax amount | dec | 13 |
| remarks | str | 120 |
| port of discharge | str | 5 |
| currency code | code | 3 |
| gross amount | dec | 15 |

Owner: Finance team.

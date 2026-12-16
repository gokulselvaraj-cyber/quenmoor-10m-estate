# Apac1Liability Route

Underwriting authority limits apply to the apac1liability route; amounts above the limit go to a referral queue.
The nightly batch picks up open apac1liability route records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| liability ref | str | 10 |
| created by | str | 12 |
| voyage ref | str | 16 |
| tax amount | dec | 13 |
| broker ref | str | 14 |
| expiry date | date | 8 |
| quantity | int | 9 |
| remarks | str | 120 |
| vessel name | str | 40 |

Owner: Underwriting team.

# Apac1Liability Tariff

Every change to a apac1liability tariff is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the apac1liability tariff; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| liability ref | str | 16 |
| broker ref | str | 14 |
| surveyor ref | str | 12 |
| priority | int | 3 |
| contact email | str | 80 |
| lien flag | bool | 1 |
| gross weight kg | dec | 11 |
| status code | code | 3 |
| expiry date | date | 8 |
| created by | str | 12 |
| port of discharge | str | 5 |
| vessel name | str | 40 |
| quantity | int | 9 |

Owner: Underwriting team.

# Iberia1Liability Tariff

Underwriting authority limits apply to the iberia1liability tariff; amounts above the limit go to a referral queue.
Every change to a iberia1liability tariff is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| liability ref | str | 12 |
| effective date | date | 8 |
| lien flag | bool | 1 |
| port of discharge | str | 5 |
| updated ts | ts | 26 |
| currency code | code | 3 |
| net amount | dec | 15 |
| vessel name | str | 40 |
| quantity | int | 9 |
| expiry date | date | 8 |

Owner: Operations team.

# Iberia1Fleet Tariff

Underwriting authority limits apply to the iberia1fleet tariff; amounts above the limit go to a referral queue.
Every change to a iberia1fleet tariff is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| fleet ref | str | 10 |
| broker ref | str | 14 |
| deductible amount | dec | 15 |
| lien flag | bool | 1 |
| settlement date | date | 8 |
| reserve amount | dec | 15 |
| currency code | code | 3 |
| rate pct | dec | 7 |
| updated ts | ts | 26 |
| tax amount | dec | 13 |
| net amount | dec | 15 |

Owner: Reinsurance team.

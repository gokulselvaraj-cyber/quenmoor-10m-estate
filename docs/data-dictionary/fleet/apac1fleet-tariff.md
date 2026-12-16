# Apac1Fleet Tariff

Underwriting authority limits apply to the apac1fleet tariff; amounts above the limit go to a referral queue.
Finance reconciles the apac1fleet tariff totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| fleet ref | str | 10 |
| vessel name | str | 40 |
| updated ts | ts | 26 |
| container count | int | 5 |
| created ts | ts | 26 |
| sum insured | dec | 15 |
| quantity | int | 9 |
| created by | str | 12 |
| port of loading | str | 5 |
| country code | code | 2 |

Owner: Operations team.

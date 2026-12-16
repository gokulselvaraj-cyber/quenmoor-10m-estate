# Levant Inland Tariff

Finance reconciles the levant inland tariff totals against the ledger at the end of each period.
Underwriting authority limits apply to the levant inland tariff; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| inland ref | str | 10 |
| line count | int | 5 |
| vessel name | str | 40 |
| currency code | code | 3 |
| tax amount | dec | 13 |
| surveyor ref | str | 12 |
| remarks | str | 120 |
| container count | int | 5 |
| port of discharge | str | 5 |
| effective date | date | 8 |
| status code | code | 3 |
| lien flag | bool | 1 |
| gross amount | dec | 15 |

Owner: Operations team.

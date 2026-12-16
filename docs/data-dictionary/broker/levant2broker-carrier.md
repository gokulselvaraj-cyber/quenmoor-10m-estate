# Levant2Broker Carrier

Finance reconciles the levant2broker carrier totals against the ledger at the end of each period.
Underwriting authority limits apply to the levant2broker carrier; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| broker ref | str | 16 |
| container count | int | 5 |
| lien flag | bool | 1 |
| vessel name | str | 40 |
| port of discharge | str | 5 |
| contact email | str | 80 |
| updated ts | ts | 26 |
| deductible amount | dec | 15 |
| currency code | code | 3 |
| gross weight kg | dec | 11 |
| peril code | code | 4 |
| remarks | str | 120 |

Owner: Operations team.

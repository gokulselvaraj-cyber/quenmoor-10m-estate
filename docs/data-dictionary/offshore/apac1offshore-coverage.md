# Apac1Offshore Coverage

Underwriting authority limits apply to the apac1offshore coverage; amounts above the limit go to a referral queue.
Finance reconciles the apac1offshore coverage totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| coverage no | str | 12 |
| offshore ref | str | 12 |
| created ts | ts | 26 |
| vessel name | str | 40 |
| updated ts | ts | 26 |
| contact email | str | 80 |
| effective date | date | 8 |
| voyage ref | str | 16 |
| approved flag | bool | 1 |
| peril code | code | 4 |
| cargo class | code | 4 |
| broker ref | str | 14 |
| container count | int | 5 |
| status code | code | 3 |

Owner: Operations team.

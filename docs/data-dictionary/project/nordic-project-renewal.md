# Nordic Project Renewal

Underwriting authority limits apply to the nordic project renewal; amounts above the limit go to a referral queue.
Finance reconciles the nordic project renewal totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| renewal no | str | 12 |
| project ref | str | 10 |
| settlement date | date | 8 |
| priority | int | 3 |
| cargo class | code | 4 |
| port of discharge | str | 5 |
| gross amount | dec | 15 |
| created ts | ts | 26 |
| tax amount | dec | 13 |
| cancelled flag | bool | 1 |
| country code | code | 2 |
| deductible amount | dec | 15 |
| sum insured | dec | 15 |
| broker ref | str | 14 |

Owner: Claims team.

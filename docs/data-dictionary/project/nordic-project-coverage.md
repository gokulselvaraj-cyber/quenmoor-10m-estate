# Nordic Project Coverage

Every change to a nordic project coverage is written to the audit table with the user id and a timestamp.
Finance reconciles the nordic project coverage totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| coverage no | str | 12 |
| project ref | str | 10 |
| currency code | code | 3 |
| lien flag | bool | 1 |
| priority | int | 3 |
| tax amount | dec | 13 |
| treaty ref | str | 12 |
| contact email | str | 80 |
| remarks | str | 120 |
| reserve amount | dec | 15 |

Owner: Claims team.

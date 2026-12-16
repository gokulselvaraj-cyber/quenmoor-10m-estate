# Nordic1Fleet Commission

Finance reconciles the nordic1fleet commission totals against the ledger at the end of each period.
Every change to a nordic1fleet commission is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| commission no | str | 12 |
| fleet ref | str | 12 |
| expiry date | date | 8 |
| gross amount | dec | 15 |
| lien flag | bool | 1 |
| treaty ref | str | 12 |
| currency code | code | 3 |
| priority | int | 3 |
| reserve amount | dec | 15 |

Owner: Claims team.

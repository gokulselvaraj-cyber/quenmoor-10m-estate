# Nordic1Project Reconciliation

The nordic1project reconciliation is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a nordic1project reconciliation is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| project ref | str | 16 |
| surveyor ref | str | 12 |
| deductible amount | dec | 15 |
| country code | code | 2 |
| sum insured | dec | 15 |
| lien flag | bool | 1 |
| net amount | dec | 15 |
| cargo class | code | 4 |
| rate pct | dec | 7 |
| gross amount | dec | 15 |
| tax amount | dec | 13 |

Owner: Finance team.

# Levant Project Reserve

Finance reconciles the levant project reserve totals against the ledger at the end of each period.
Every change to a levant project reserve is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| project ref | str | 12 |
| sum insured | dec | 15 |
| peril code | code | 4 |
| cargo class | code | 4 |
| net amount | dec | 15 |
| deductible amount | dec | 15 |
| created ts | ts | 26 |
| remarks | str | 120 |
| voyage ref | str | 16 |

Owner: Claims team.

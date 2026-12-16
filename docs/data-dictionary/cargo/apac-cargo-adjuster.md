# Apac Cargo Adjuster

Finance reconciles the apac cargo adjuster totals against the ledger at the end of each period.
The nightly batch picks up open apac cargo adjuster records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| adjuster no | str | 12 |
| cargo ref | str | 10 |
| approved flag | bool | 1 |
| created ts | ts | 26 |
| peril code | code | 4 |
| port of loading | str | 5 |
| reserve amount | dec | 15 |
| priority | int | 3 |
| rate pct | dec | 7 |
| tax amount | dec | 13 |
| deductible amount | dec | 15 |
| sum insured | dec | 15 |

Owner: Operations team.

# Nordic1Storage Renewal

The nordic1storage renewal is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the nordic1storage renewal totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| renewal no | str | 12 |
| storage ref | str | 12 |
| created ts | ts | 26 |
| updated ts | ts | 26 |
| broker ref | str | 14 |
| insured name | str | 60 |
| surveyor ref | str | 12 |
| sum insured | dec | 15 |
| vessel name | str | 40 |
| created by | str | 12 |
| cancelled flag | bool | 1 |
| effective date | date | 8 |
| container count | int | 5 |
| status code | code | 3 |

Owner: Finance team.

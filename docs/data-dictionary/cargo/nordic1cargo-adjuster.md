# Nordic1Cargo Adjuster

Finance reconciles the nordic1cargo adjuster totals against the ledger at the end of each period.
The nightly batch picks up open nordic1cargo adjuster records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| adjuster no | str | 12 |
| cargo ref | str | 12 |
| cancelled flag | bool | 1 |
| effective date | date | 8 |
| settlement date | date | 8 |
| net amount | dec | 15 |
| port of loading | str | 5 |
| expiry date | date | 8 |
| tax amount | dec | 13 |
| rate pct | dec | 7 |
| currency code | code | 3 |
| peril code | code | 4 |
| container count | int | 5 |

Owner: Underwriting team.

# Nordic1Storage Reserve

Finance reconciles the nordic1storage reserve totals against the ledger at the end of each period.
The nightly batch picks up open nordic1storage reserve records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| storage ref | str | 12 |
| effective date | date | 8 |
| line count | int | 5 |
| updated ts | ts | 26 |
| surveyor ref | str | 12 |
| rate pct | dec | 7 |
| status code | code | 3 |
| cancelled flag | bool | 1 |

Owner: Underwriting team.

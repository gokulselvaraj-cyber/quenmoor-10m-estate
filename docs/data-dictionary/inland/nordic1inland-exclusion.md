# Nordic1Inland Exclusion

Finance reconciles the nordic1inland exclusion totals against the ledger at the end of each period.
The nightly batch picks up open nordic1inland exclusion records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| inland ref | str | 10 |
| expiry date | date | 8 |
| cargo class | code | 4 |
| remarks | str | 120 |
| priority | int | 3 |
| rate pct | dec | 7 |
| status code | code | 3 |
| port of discharge | str | 5 |
| tax amount | dec | 13 |

Owner: Reinsurance team.

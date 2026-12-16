# Nordic1Marine Recovery

The nightly batch picks up open nordic1marine recovery records and carries them into the bordereau extract.
Finance reconciles the nordic1marine recovery totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| marine ref | str | 10 |
| line count | int | 5 |
| voyage ref | str | 16 |
| expiry date | date | 8 |
| country code | code | 2 |
| rate pct | dec | 7 |
| status code | code | 3 |
| peril code | code | 4 |
| treaty ref | str | 12 |
| remarks | str | 120 |
| broker ref | str | 14 |

Owner: Claims team.

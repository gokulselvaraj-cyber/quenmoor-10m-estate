# Nordic Reinsurance Cancellation

The nightly batch picks up open nordic reinsurance cancellation records and carries them into the bordereau extract.
Finance reconciles the nordic reinsurance cancellation totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| cancellation no | str | 12 |
| reinsurance ref | str | 10 |
| reserve amount | dec | 15 |
| gross weight kg | dec | 11 |
| rate pct | dec | 7 |
| expiry date | date | 8 |
| country code | code | 2 |
| cargo class | code | 4 |
| container count | int | 5 |
| cancelled flag | bool | 1 |

Owner: Reinsurance team.

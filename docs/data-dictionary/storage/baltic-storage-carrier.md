# Baltic Storage Carrier

Finance reconciles the baltic storage carrier totals against the ledger at the end of each period.
The nightly batch picks up open baltic storage carrier records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| storage ref | str | 12 |
| remarks | str | 120 |
| reserve amount | dec | 15 |
| currency code | code | 3 |
| expiry date | date | 8 |
| treaty ref | str | 12 |
| cancelled flag | bool | 1 |
| rate pct | dec | 7 |

Owner: Underwriting team.

# Baltic1Marine Reconciliation

The nightly batch picks up open baltic1marine reconciliation records and carries them into the bordereau extract.
The baltic1marine reconciliation is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| marine ref | str | 12 |
| currency code | code | 3 |
| expiry date | date | 8 |
| broker ref | str | 14 |
| priority | int | 3 |
| rate pct | dec | 7 |
| created by | str | 12 |
| approved flag | bool | 1 |
| created ts | ts | 26 |
| gross amount | dec | 15 |
| container count | int | 5 |
| reserve amount | dec | 15 |

Owner: Reinsurance team.

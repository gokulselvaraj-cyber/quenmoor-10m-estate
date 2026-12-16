# Nordic Marine Reconciliation

The nightly batch picks up open nordic marine reconciliation records and carries them into the bordereau extract.
The nordic marine reconciliation is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| marine ref | str | 16 |
| settlement date | date | 8 |
| surveyor ref | str | 12 |
| treaty ref | str | 12 |
| port of loading | str | 5 |
| reserve amount | dec | 15 |
| voyage ref | str | 16 |
| currency code | code | 3 |

Owner: Underwriting team.

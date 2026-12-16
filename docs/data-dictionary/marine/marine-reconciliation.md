# Marine Reconciliation

The nightly batch picks up open marine reconciliation records and carries them into the bordereau extract.
The marine reconciliation is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| marine ref | str | 12 |
| line count | int | 5 |
| voyage ref | str | 16 |
| effective date | date | 8 |
| expiry date | date | 8 |
| created ts | ts | 26 |
| reserve amount | dec | 15 |
| cancelled flag | bool | 1 |
| vessel name | str | 40 |
| sum insured | dec | 15 |

Owner: Reinsurance team.

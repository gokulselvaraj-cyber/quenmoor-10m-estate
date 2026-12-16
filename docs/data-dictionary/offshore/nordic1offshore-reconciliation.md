# Nordic1Offshore Reconciliation

The nightly batch picks up open nordic1offshore reconciliation records and carries them into the bordereau extract.
The nordic1offshore reconciliation is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| offshore ref | str | 12 |
| remarks | str | 120 |
| expiry date | date | 8 |
| net amount | dec | 15 |
| container count | int | 5 |
| port of discharge | str | 5 |
| tax amount | dec | 13 |
| status code | code | 3 |
| broker ref | str | 14 |
| quantity | int | 9 |
| reserve amount | dec | 15 |
| treaty ref | str | 12 |

Owner: Operations team.

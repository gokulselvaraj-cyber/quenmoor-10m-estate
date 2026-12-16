# Nordic1Transit Surveyor

Finance reconciles the nordic1transit surveyor totals against the ledger at the end of each period.
The nordic1transit surveyor is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| surveyor no | str | 12 |
| transit ref | str | 12 |
| broker ref | str | 14 |
| expiry date | date | 8 |
| reserve amount | dec | 15 |
| created by | str | 12 |
| status code | code | 3 |
| settlement date | date | 8 |
| effective date | date | 8 |
| approved flag | bool | 1 |
| quantity | int | 9 |
| updated ts | ts | 26 |
| port of loading | str | 5 |

Owner: Operations team.

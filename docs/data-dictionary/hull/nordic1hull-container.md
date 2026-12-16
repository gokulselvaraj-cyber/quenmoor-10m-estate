# Nordic1Hull Container

The nordic1hull container is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open nordic1hull container records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| hull ref | str | 12 |
| approved flag | bool | 1 |
| broker ref | str | 14 |
| cancelled flag | bool | 1 |
| quantity | int | 9 |
| treaty ref | str | 12 |
| peril code | code | 4 |
| currency code | code | 3 |
| effective date | date | 8 |
| expiry date | date | 8 |

Owner: Underwriting team.

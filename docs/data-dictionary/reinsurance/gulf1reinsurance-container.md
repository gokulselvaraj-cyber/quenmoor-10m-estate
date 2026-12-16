# Gulf1Reinsurance Container

The gulf1reinsurance container is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open gulf1reinsurance container records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| reinsurance ref | str | 16 |
| currency code | code | 3 |
| cancelled flag | bool | 1 |
| tax amount | dec | 13 |
| broker ref | str | 14 |
| voyage ref | str | 16 |
| approved flag | bool | 1 |
| net amount | dec | 15 |

Owner: Claims team.

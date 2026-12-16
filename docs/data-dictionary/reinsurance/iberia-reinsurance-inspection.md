# Iberia Reinsurance Inspection

The iberia reinsurance inspection is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open iberia reinsurance inspection records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| reinsurance ref | str | 10 |
| gross weight kg | dec | 11 |
| remarks | str | 120 |
| approved flag | bool | 1 |
| expiry date | date | 8 |
| peril code | code | 4 |
| created by | str | 12 |
| broker ref | str | 14 |
| treaty ref | str | 12 |
| container count | int | 5 |
| created ts | ts | 26 |

Owner: Claims team.

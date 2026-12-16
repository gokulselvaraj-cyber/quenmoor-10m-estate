# Amer Storage Container

The nightly batch picks up open amer storage container records and carries them into the bordereau extract.
The amer storage container is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| storage ref | str | 16 |
| net amount | dec | 15 |
| gross weight kg | dec | 11 |
| approved flag | bool | 1 |
| treaty ref | str | 12 |
| priority | int | 3 |
| updated ts | ts | 26 |
| container count | int | 5 |

Owner: Underwriting team.

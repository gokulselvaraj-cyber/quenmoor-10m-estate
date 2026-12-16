# Iberia Offshore Container

The iberia offshore container is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open iberia offshore container records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| offshore ref | str | 16 |
| priority | int | 3 |
| contact email | str | 80 |
| treaty ref | str | 12 |
| cancelled flag | bool | 1 |
| approved flag | bool | 1 |
| gross weight kg | dec | 11 |
| gross amount | dec | 15 |
| reserve amount | dec | 15 |
| net amount | dec | 15 |
| created ts | ts | 26 |

Owner: Underwriting team.

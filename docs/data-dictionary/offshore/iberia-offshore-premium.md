# Iberia Offshore Premium

The nightly batch picks up open iberia offshore premium records and carries them into the bordereau extract.
The iberia offshore premium is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| premium no | str | 12 |
| offshore ref | str | 16 |
| treaty ref | str | 12 |
| created ts | ts | 26 |
| surveyor ref | str | 12 |
| approved flag | bool | 1 |
| cargo class | code | 4 |
| tax amount | dec | 13 |
| contact email | str | 80 |
| reserve amount | dec | 15 |

Owner: Underwriting team.

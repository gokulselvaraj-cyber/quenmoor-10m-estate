# Emea Cargo Inspection

The nightly batch picks up open emea cargo inspection records and carries them into the bordereau extract.
The emea cargo inspection is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| cargo ref | str | 16 |
| approved flag | bool | 1 |
| currency code | code | 3 |
| port of loading | str | 5 |
| port of discharge | str | 5 |
| cancelled flag | bool | 1 |
| treaty ref | str | 12 |
| quantity | int | 9 |
| priority | int | 3 |
| tax amount | dec | 13 |
| cargo class | code | 4 |
| surveyor ref | str | 12 |

Owner: Operations team.

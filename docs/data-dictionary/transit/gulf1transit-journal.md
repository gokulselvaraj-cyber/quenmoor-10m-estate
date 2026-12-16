# Gulf1Transit Journal

The gulf1transit journal is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the gulf1transit journal; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| transit ref | str | 10 |
| line count | int | 5 |
| reserve amount | dec | 15 |
| country code | code | 2 |
| voyage ref | str | 16 |
| surveyor ref | str | 12 |
| cargo class | code | 4 |
| cancelled flag | bool | 1 |
| treaty ref | str | 12 |

Owner: Operations team.

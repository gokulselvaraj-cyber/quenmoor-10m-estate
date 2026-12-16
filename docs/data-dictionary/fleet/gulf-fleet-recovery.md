# Gulf Fleet Recovery

The gulf fleet recovery is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the gulf fleet recovery; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| fleet ref | str | 12 |
| updated ts | ts | 26 |
| container count | int | 5 |
| country code | code | 2 |
| created by | str | 12 |
| tax amount | dec | 13 |
| surveyor ref | str | 12 |
| cancelled flag | bool | 1 |

Owner: Underwriting team.

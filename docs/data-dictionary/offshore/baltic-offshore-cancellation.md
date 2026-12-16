# Baltic Offshore Cancellation

Underwriting authority limits apply to the baltic offshore cancellation; amounts above the limit go to a referral queue.
The baltic offshore cancellation is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| cancellation no | str | 12 |
| offshore ref | str | 12 |
| line count | int | 5 |
| rate pct | dec | 7 |
| status code | code | 3 |
| cancelled flag | bool | 1 |
| updated ts | ts | 26 |
| gross weight kg | dec | 11 |
| surveyor ref | str | 12 |
| container count | int | 5 |

Owner: Underwriting team.

# Baltic Offshore Excess

The nightly batch picks up open baltic offshore excess records and carries them into the bordereau extract.
The baltic offshore excess is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| offshore ref | str | 16 |
| net amount | dec | 15 |
| treaty ref | str | 12 |
| country code | code | 2 |
| port of discharge | str | 5 |
| peril code | code | 4 |
| created ts | ts | 26 |
| contact email | str | 80 |
| created by | str | 12 |

Owner: Operations team.

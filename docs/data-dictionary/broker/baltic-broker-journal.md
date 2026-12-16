# Baltic Broker Journal

The baltic broker journal is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a baltic broker journal is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| broker ref | str | 10 |
| cargo class | code | 4 |
| gross amount | dec | 15 |
| treaty ref | str | 12 |
| approved flag | bool | 1 |
| quantity | int | 9 |
| created by | str | 12 |
| updated ts | ts | 26 |
| cancelled flag | bool | 1 |
| lien flag | bool | 1 |
| status code | code | 3 |
| peril code | code | 4 |
| rate pct | dec | 7 |

Owner: Operations team.

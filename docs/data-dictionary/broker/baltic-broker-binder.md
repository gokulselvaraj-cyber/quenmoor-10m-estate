# Baltic Broker Binder

The baltic broker binder is created when the broker binds cover and is closed once the final settlement is posted.
The baltic broker binder is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| binder no | str | 12 |
| broker ref | str | 10 |
| port of discharge | str | 5 |
| remarks | str | 120 |
| cancelled flag | bool | 1 |
| gross amount | dec | 15 |
| peril code | code | 4 |
| line count | int | 5 |
| status code | code | 3 |
| reserve amount | dec | 15 |
| gross weight kg | dec | 11 |
| sum insured | dec | 15 |
| updated ts | ts | 26 |

Owner: Claims team.

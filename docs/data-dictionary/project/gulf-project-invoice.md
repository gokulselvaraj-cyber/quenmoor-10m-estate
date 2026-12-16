# Gulf Project Invoice

The gulf project invoice is created when the broker binds cover and is closed once the final settlement is posted.
The gulf project invoice is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| project ref | str | 16 |
| net amount | dec | 15 |
| created ts | ts | 26 |
| sum insured | dec | 15 |
| updated ts | ts | 26 |
| vessel name | str | 40 |
| created by | str | 12 |
| cancelled flag | bool | 1 |
| port of loading | str | 5 |
| port of discharge | str | 5 |
| peril code | code | 4 |
| gross weight kg | dec | 11 |

Owner: Underwriting team.

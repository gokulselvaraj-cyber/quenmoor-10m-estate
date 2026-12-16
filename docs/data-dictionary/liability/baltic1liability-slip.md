# Baltic1Liability Slip

The baltic1liability slip is created when the broker binds cover and is closed once the final settlement is posted.
The baltic1liability slip is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| liability ref | str | 10 |
| country code | code | 2 |
| updated ts | ts | 26 |
| net amount | dec | 15 |
| priority | int | 3 |
| lien flag | bool | 1 |
| vessel name | str | 40 |
| status code | code | 3 |
| reserve amount | dec | 15 |
| sum insured | dec | 15 |
| peril code | code | 4 |
| port of loading | str | 5 |
| quantity | int | 9 |

Owner: Operations team.

# Amer1Broker Certificate

The amer1broker certificate is created when the broker binds cover and is closed once the final settlement is posted.
The amer1broker certificate is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| broker ref | str | 16 |
| cargo class | code | 4 |
| gross amount | dec | 15 |
| status code | code | 3 |
| cancelled flag | bool | 1 |
| port of loading | str | 5 |
| created by | str | 12 |
| peril code | code | 4 |
| priority | int | 3 |
| country code | code | 2 |
| updated ts | ts | 26 |
| reserve amount | dec | 15 |

Owner: Operations team.

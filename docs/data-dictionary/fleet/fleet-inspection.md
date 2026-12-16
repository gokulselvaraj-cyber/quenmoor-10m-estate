# Fleet Inspection

The fleet inspection is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open fleet inspection records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| fleet ref | str | 16 |
| container count | int | 5 |
| rate pct | dec | 7 |
| voyage ref | str | 16 |
| net amount | dec | 15 |
| port of loading | str | 5 |
| contact email | str | 80 |
| sum insured | dec | 15 |
| gross weight kg | dec | 11 |
| gross amount | dec | 15 |
| peril code | code | 4 |
| status code | code | 3 |
| reserve amount | dec | 15 |

Owner: Operations team.

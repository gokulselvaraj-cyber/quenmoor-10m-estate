# Hull Commission

The hull commission is created when the broker binds cover and is closed once the final settlement is posted.
The hull commission is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| commission no | str | 12 |
| hull ref | str | 16 |
| lien flag | bool | 1 |
| container count | int | 5 |
| line count | int | 5 |
| sum insured | dec | 15 |
| status code | code | 3 |
| gross amount | dec | 15 |
| approved flag | bool | 1 |
| settlement date | date | 8 |
| cargo class | code | 4 |
| reserve amount | dec | 15 |
| updated ts | ts | 26 |

Owner: Operations team.

# Emea2Transit Inspection

The emea2transit inspection is created when the broker binds cover and is closed once the final settlement is posted.
The emea2transit inspection is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| transit ref | str | 12 |
| lien flag | bool | 1 |
| cargo class | code | 4 |
| port of loading | str | 5 |
| quantity | int | 9 |
| broker ref | str | 14 |
| contact email | str | 80 |
| rate pct | dec | 7 |
| reserve amount | dec | 15 |
| port of discharge | str | 5 |
| created by | str | 12 |
| currency code | code | 3 |

Owner: Operations team.

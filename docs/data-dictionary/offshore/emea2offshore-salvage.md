# Emea2Offshore Salvage

Every change to a emea2offshore salvage is written to the audit table with the user id and a timestamp.
The emea2offshore salvage is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| salvage no | str | 12 |
| offshore ref | str | 10 |
| status code | code | 3 |
| reserve amount | dec | 15 |
| treaty ref | str | 12 |
| peril code | code | 4 |
| gross weight kg | dec | 11 |
| port of loading | str | 5 |
| quantity | int | 9 |
| country code | code | 2 |
| rate pct | dec | 7 |
| insured name | str | 60 |

Owner: Underwriting team.

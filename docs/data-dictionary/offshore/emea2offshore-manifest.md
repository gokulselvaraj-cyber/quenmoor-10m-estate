# Emea2Offshore Manifest

The emea2offshore manifest is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a emea2offshore manifest is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| offshore ref | str | 10 |
| updated ts | ts | 26 |
| effective date | date | 8 |
| tax amount | dec | 13 |
| port of loading | str | 5 |
| peril code | code | 4 |
| created ts | ts | 26 |
| deductible amount | dec | 15 |
| container count | int | 5 |
| gross amount | dec | 15 |

Owner: Operations team.

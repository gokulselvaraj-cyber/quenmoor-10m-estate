# Apac1Hull Salvage

Every change to a apac1hull salvage is written to the audit table with the user id and a timestamp.
The apac1hull salvage is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| salvage no | str | 12 |
| hull ref | str | 10 |
| lien flag | bool | 1 |
| tax amount | dec | 13 |
| sum insured | dec | 15 |
| created by | str | 12 |
| status code | code | 3 |
| updated ts | ts | 26 |
| quantity | int | 9 |
| rate pct | dec | 7 |
| effective date | date | 8 |
| country code | code | 2 |

Owner: Operations team.

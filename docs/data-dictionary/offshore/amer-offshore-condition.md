# Amer Offshore Condition

Every change to a amer offshore condition is written to the audit table with the user id and a timestamp.
The amer offshore condition is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| offshore ref | str | 12 |
| remarks | str | 120 |
| effective date | date | 8 |
| line count | int | 5 |
| peril code | code | 4 |
| quantity | int | 9 |
| contact email | str | 80 |
| rate pct | dec | 7 |
| gross amount | dec | 15 |
| broker ref | str | 14 |
| country code | code | 2 |
| container count | int | 5 |
| reserve amount | dec | 15 |

Owner: Finance team.

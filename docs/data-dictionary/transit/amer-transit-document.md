# Amer Transit Document

Every change to a amer transit document is written to the audit table with the user id and a timestamp.
The amer transit document is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| transit ref | str | 10 |
| port of loading | str | 5 |
| updated ts | ts | 26 |
| gross amount | dec | 15 |
| rate pct | dec | 7 |
| contact email | str | 80 |
| country code | code | 2 |
| deductible amount | dec | 15 |
| vessel name | str | 40 |
| line count | int | 5 |
| container count | int | 5 |
| created by | str | 12 |
| approved flag | bool | 1 |

Owner: Finance team.

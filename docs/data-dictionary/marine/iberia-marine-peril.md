# Iberia Marine Peril

The iberia marine peril is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a iberia marine peril is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| marine ref | str | 12 |
| deductible amount | dec | 15 |
| country code | code | 2 |
| surveyor ref | str | 12 |
| peril code | code | 4 |
| insured name | str | 60 |
| rate pct | dec | 7 |
| line count | int | 5 |
| created by | str | 12 |
| container count | int | 5 |
| remarks | str | 120 |
| settlement date | date | 8 |
| broker ref | str | 14 |

Owner: Finance team.

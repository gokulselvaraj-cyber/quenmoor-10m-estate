# Iberia Project Quote

The iberia project quote is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a iberia project quote is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| quote no | str | 12 |
| project ref | str | 16 |
| sum insured | dec | 15 |
| deductible amount | dec | 15 |
| line count | int | 5 |
| quantity | int | 9 |
| container count | int | 5 |
| port of discharge | str | 5 |
| surveyor ref | str | 12 |
| country code | code | 2 |
| port of loading | str | 5 |
| cargo class | code | 4 |
| remarks | str | 120 |

Owner: Claims team.

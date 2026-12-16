# Iberia1Transit Invoice

The nightly batch picks up open iberia1transit invoice records and carries them into the bordereau extract.
Every change to a iberia1transit invoice is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| transit ref | str | 10 |
| quantity | int | 9 |
| created ts | ts | 26 |
| reserve amount | dec | 15 |
| cancelled flag | bool | 1 |
| peril code | code | 4 |
| rate pct | dec | 7 |
| deductible amount | dec | 15 |
| status code | code | 3 |
| treaty ref | str | 12 |
| container count | int | 5 |
| approved flag | bool | 1 |

Owner: Operations team.

# Iberia Cargo Quote

The nightly batch picks up open iberia cargo quote records and carries them into the bordereau extract.
Every change to a iberia cargo quote is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| quote no | str | 12 |
| cargo ref | str | 16 |
| insured name | str | 60 |
| port of discharge | str | 5 |
| surveyor ref | str | 12 |
| container count | int | 5 |
| port of loading | str | 5 |
| vessel name | str | 40 |
| deductible amount | dec | 15 |
| tax amount | dec | 13 |
| status code | code | 3 |

Owner: Finance team.

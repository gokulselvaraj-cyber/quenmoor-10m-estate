# Levant Offshore Limit

Every change to a levant offshore limit is written to the audit table with the user id and a timestamp.
The nightly batch picks up open levant offshore limit records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| offshore ref | str | 16 |
| container count | int | 5 |
| updated ts | ts | 26 |
| currency code | code | 3 |
| approved flag | bool | 1 |
| cancelled flag | bool | 1 |
| deductible amount | dec | 15 |
| cargo class | code | 4 |
| quantity | int | 9 |
| insured name | str | 60 |
| port of loading | str | 5 |
| line count | int | 5 |
| sum insured | dec | 15 |

Owner: Finance team.

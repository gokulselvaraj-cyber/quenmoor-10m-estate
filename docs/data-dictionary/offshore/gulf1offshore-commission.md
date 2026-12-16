# Gulf1Offshore Commission

The nightly batch picks up open gulf1offshore commission records and carries them into the bordereau extract.
Every change to a gulf1offshore commission is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| commission no | str | 12 |
| offshore ref | str | 12 |
| port of loading | str | 5 |
| container count | int | 5 |
| lien flag | bool | 1 |
| currency code | code | 3 |
| line count | int | 5 |
| voyage ref | str | 16 |
| insured name | str | 60 |
| sum insured | dec | 15 |
| port of discharge | str | 5 |
| quantity | int | 9 |

Owner: Finance team.

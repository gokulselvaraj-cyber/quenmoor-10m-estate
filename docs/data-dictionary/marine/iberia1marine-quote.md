# Iberia1Marine Quote

Every change to a iberia1marine quote is written to the audit table with the user id and a timestamp.
The nightly batch picks up open iberia1marine quote records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| quote no | str | 12 |
| marine ref | str | 12 |
| status code | code | 3 |
| lien flag | bool | 1 |
| country code | code | 2 |
| gross weight kg | dec | 11 |
| quantity | int | 9 |
| currency code | code | 3 |
| port of discharge | str | 5 |

Owner: Claims team.

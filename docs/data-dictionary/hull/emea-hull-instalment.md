# Emea Hull Instalment

Every change to a emea hull instalment is written to the audit table with the user id and a timestamp.
The nightly batch picks up open emea hull instalment records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| hull ref | str | 16 |
| insured name | str | 60 |
| voyage ref | str | 16 |
| cancelled flag | bool | 1 |
| currency code | code | 3 |
| updated ts | ts | 26 |
| deductible amount | dec | 15 |
| country code | code | 2 |

Owner: Finance team.

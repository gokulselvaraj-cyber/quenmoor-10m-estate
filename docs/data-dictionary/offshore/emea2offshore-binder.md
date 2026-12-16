# Emea2Offshore Binder

Every change to a emea2offshore binder is written to the audit table with the user id and a timestamp.
The nightly batch picks up open emea2offshore binder records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| binder no | str | 12 |
| offshore ref | str | 16 |
| insured name | str | 60 |
| priority | int | 3 |
| container count | int | 5 |
| lien flag | bool | 1 |
| broker ref | str | 14 |
| peril code | code | 4 |
| line count | int | 5 |
| quantity | int | 9 |
| cargo class | code | 4 |
| cancelled flag | bool | 1 |
| status code | code | 3 |

Owner: Finance team.

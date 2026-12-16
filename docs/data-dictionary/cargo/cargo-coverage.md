# Cargo Coverage

Every change to a cargo coverage is written to the audit table with the user id and a timestamp.
The nightly batch picks up open cargo coverage records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| coverage no | str | 12 |
| cargo ref | str | 16 |
| contact email | str | 80 |
| vessel name | str | 40 |
| container count | int | 5 |
| lien flag | bool | 1 |
| insured name | str | 60 |
| remarks | str | 120 |
| gross amount | dec | 15 |
| approved flag | bool | 1 |
| currency code | code | 3 |
| created by | str | 12 |
| expiry date | date | 8 |

Owner: Finance team.

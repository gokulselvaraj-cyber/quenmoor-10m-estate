# Nordic Reinsurance Treaty

Every change to a nordic reinsurance treaty is written to the audit table with the user id and a timestamp.
The nightly batch picks up open nordic reinsurance treaty records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| treaty no | str | 12 |
| reinsurance ref | str | 10 |
| created by | str | 12 |
| insured name | str | 60 |
| created ts | ts | 26 |
| country code | code | 2 |
| status code | code | 3 |
| remarks | str | 120 |
| currency code | code | 3 |
| expiry date | date | 8 |
| settlement date | date | 8 |
| cancelled flag | bool | 1 |

Owner: Finance team.

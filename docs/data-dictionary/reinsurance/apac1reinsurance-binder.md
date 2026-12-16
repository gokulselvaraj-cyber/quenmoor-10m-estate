# Apac1Reinsurance Binder

Every change to a apac1reinsurance binder is written to the audit table with the user id and a timestamp.
Finance reconciles the apac1reinsurance binder totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| binder no | str | 12 |
| reinsurance ref | str | 16 |
| lien flag | bool | 1 |
| insured name | str | 60 |
| container count | int | 5 |
| created ts | ts | 26 |
| created by | str | 12 |
| voyage ref | str | 16 |
| approved flag | bool | 1 |
| country code | code | 2 |
| status code | code | 3 |
| currency code | code | 3 |
| expiry date | date | 8 |

Owner: Reinsurance team.

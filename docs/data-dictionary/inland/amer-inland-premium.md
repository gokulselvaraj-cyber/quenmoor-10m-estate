# Amer Inland Premium

Every change to a amer inland premium is written to the audit table with the user id and a timestamp.
Finance reconciles the amer inland premium totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| premium no | str | 12 |
| inland ref | str | 10 |
| status code | code | 3 |
| created by | str | 12 |
| insured name | str | 60 |
| country code | code | 2 |
| priority | int | 3 |
| surveyor ref | str | 12 |
| lien flag | bool | 1 |

Owner: Finance team.

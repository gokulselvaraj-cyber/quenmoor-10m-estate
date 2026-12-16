# Gulf Offshore Reconciliation

Finance reconciles the gulf offshore reconciliation totals against the ledger at the end of each period.
Every change to a gulf offshore reconciliation is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| offshore ref | str | 10 |
| updated ts | ts | 26 |
| cancelled flag | bool | 1 |
| insured name | str | 60 |
| country code | code | 2 |
| created by | str | 12 |
| currency code | code | 3 |
| remarks | str | 120 |
| contact email | str | 80 |

Owner: Operations team.

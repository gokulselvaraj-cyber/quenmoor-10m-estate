# Gulf Marine Depot

Every change to a gulf marine depot is written to the audit table with the user id and a timestamp.
Finance reconciles the gulf marine depot totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| marine ref | str | 10 |
| peril code | code | 4 |
| lien flag | bool | 1 |
| created ts | ts | 26 |
| broker ref | str | 14 |
| contact email | str | 80 |
| insured name | str | 60 |
| cargo class | code | 4 |
| country code | code | 2 |
| currency code | code | 3 |
| voyage ref | str | 16 |
| settlement date | date | 8 |

Owner: Reinsurance team.

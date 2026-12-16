# Nordic1Offshore Adjuster

Finance reconciles the nordic1offshore adjuster totals against the ledger at the end of each period.
Every change to a nordic1offshore adjuster is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| adjuster no | str | 12 |
| offshore ref | str | 12 |
| line count | int | 5 |
| contact email | str | 80 |
| status code | code | 3 |
| gross amount | dec | 15 |
| updated ts | ts | 26 |
| cargo class | code | 4 |
| settlement date | date | 8 |
| country code | code | 2 |
| insured name | str | 60 |
| currency code | code | 3 |
| remarks | str | 120 |
| effective date | date | 8 |

Owner: Reinsurance team.

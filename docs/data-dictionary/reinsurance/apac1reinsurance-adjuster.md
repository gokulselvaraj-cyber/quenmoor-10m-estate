# Apac1Reinsurance Adjuster

Every change to a apac1reinsurance adjuster is written to the audit table with the user id and a timestamp.
Finance reconciles the apac1reinsurance adjuster totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| adjuster no | str | 12 |
| reinsurance ref | str | 16 |
| broker ref | str | 14 |
| insured name | str | 60 |
| peril code | code | 4 |
| created ts | ts | 26 |
| port of loading | str | 5 |
| container count | int | 5 |
| updated ts | ts | 26 |
| remarks | str | 120 |

Owner: Reinsurance team.

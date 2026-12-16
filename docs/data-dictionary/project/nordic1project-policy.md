# Nordic1Project Policy

Every change to a nordic1project policy is written to the audit table with the user id and a timestamp.
Finance reconciles the nordic1project policy totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| project ref | str | 10 |
| cancelled flag | bool | 1 |
| contact email | str | 80 |
| country code | code | 2 |
| approved flag | bool | 1 |
| insured name | str | 60 |
| port of loading | str | 5 |
| broker ref | str | 14 |
| peril code | code | 4 |

Owner: Claims team.

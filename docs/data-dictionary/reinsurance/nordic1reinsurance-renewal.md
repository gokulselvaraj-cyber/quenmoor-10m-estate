# Nordic1Reinsurance Renewal

Finance reconciles the nordic1reinsurance renewal totals against the ledger at the end of each period.
Every change to a nordic1reinsurance renewal is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| renewal no | str | 12 |
| reinsurance ref | str | 12 |
| gross amount | dec | 15 |
| cancelled flag | bool | 1 |
| insured name | str | 60 |
| tax amount | dec | 13 |
| port of discharge | str | 5 |
| vessel name | str | 40 |
| currency code | code | 3 |

Owner: Underwriting team.

# Reinsurance Ledger

Every change to a reinsurance ledger is written to the audit table with the user id and a timestamp.
Every change to a reinsurance ledger is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| reinsurance ref | str | 16 |
| status code | code | 3 |
| created by | str | 12 |
| port of loading | str | 5 |
| insured name | str | 60 |
| expiry date | date | 8 |
| currency code | code | 3 |
| tax amount | dec | 13 |
| treaty ref | str | 12 |
| updated ts | ts | 26 |

Owner: Finance team.

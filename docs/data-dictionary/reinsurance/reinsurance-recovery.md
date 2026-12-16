# Reinsurance Recovery

Finance reconciles the reinsurance recovery totals against the ledger at the end of each period.
Every change to a reinsurance recovery is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| reinsurance ref | str | 12 |
| expiry date | date | 8 |
| priority | int | 3 |
| line count | int | 5 |
| lien flag | bool | 1 |
| remarks | str | 120 |
| vessel name | str | 40 |
| insured name | str | 60 |

Owner: Claims team.

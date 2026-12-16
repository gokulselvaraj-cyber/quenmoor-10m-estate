# Levant2Reinsurance Exclusion

Every change to a levant2reinsurance exclusion is written to the audit table with the user id and a timestamp.
Finance reconciles the levant2reinsurance exclusion totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| reinsurance ref | str | 16 |
| created by | str | 12 |
| contact email | str | 80 |
| port of discharge | str | 5 |
| treaty ref | str | 12 |
| rate pct | dec | 7 |
| expiry date | date | 8 |
| country code | code | 2 |
| currency code | code | 3 |
| cancelled flag | bool | 1 |
| settlement date | date | 8 |
| cargo class | code | 4 |
| port of loading | str | 5 |

Owner: Reinsurance team.

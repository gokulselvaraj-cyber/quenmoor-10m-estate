# Iberia1Reinsurance Voyage

Every change to a iberia1reinsurance voyage is written to the audit table with the user id and a timestamp.
Finance reconciles the iberia1reinsurance voyage totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| voyage no | str | 12 |
| reinsurance ref | str | 12 |
| rate pct | dec | 7 |
| line count | int | 5 |
| cargo class | code | 4 |
| status code | code | 3 |
| sum insured | dec | 15 |
| created by | str | 12 |
| port of loading | str | 5 |
| remarks | str | 120 |
| surveyor ref | str | 12 |
| currency code | code | 3 |
| broker ref | str | 14 |

Owner: Reinsurance team.

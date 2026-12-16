# Apac1Cargo Commission

Every change to a apac1cargo commission is written to the audit table with the user id and a timestamp.
Finance reconciles the apac1cargo commission totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| commission no | str | 12 |
| cargo ref | str | 10 |
| peril code | code | 4 |
| treaty ref | str | 12 |
| tax amount | dec | 13 |
| cargo class | code | 4 |
| status code | code | 3 |
| created by | str | 12 |
| broker ref | str | 14 |

Owner: Reinsurance team.

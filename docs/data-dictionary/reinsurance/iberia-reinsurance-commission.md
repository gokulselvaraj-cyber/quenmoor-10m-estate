# Iberia Reinsurance Commission

Every change to a iberia reinsurance commission is written to the audit table with the user id and a timestamp.
Finance reconciles the iberia reinsurance commission totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| commission no | str | 12 |
| reinsurance ref | str | 16 |
| created by | str | 12 |
| gross amount | dec | 15 |
| peril code | code | 4 |
| rate pct | dec | 7 |
| line count | int | 5 |
| sum insured | dec | 15 |
| cargo class | code | 4 |

Owner: Claims team.

# Iberia1Broker Referral

Every change to a iberia1broker referral is written to the audit table with the user id and a timestamp.
Finance reconciles the iberia1broker referral totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| broker ref | str | 16 |
| contact email | str | 80 |
| gross amount | dec | 15 |
| net amount | dec | 15 |
| peril code | code | 4 |
| created by | str | 12 |
| cargo class | code | 4 |
| priority | int | 3 |
| rate pct | dec | 7 |
| country code | code | 2 |

Owner: Reinsurance team.

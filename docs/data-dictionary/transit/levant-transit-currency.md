# Levant Transit Currency

Finance reconciles the levant transit currency totals against the ledger at the end of each period.
Underwriting authority limits apply to the levant transit currency; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| currency no | str | 12 |
| transit ref | str | 16 |
| gross amount | dec | 15 |
| surveyor ref | str | 12 |
| broker ref | str | 14 |
| container count | int | 5 |
| status code | code | 3 |
| port of loading | str | 5 |
| cargo class | code | 4 |
| port of discharge | str | 5 |
| voyage ref | str | 16 |
| settlement date | date | 8 |
| rate pct | dec | 7 |
| treaty ref | str | 12 |

Owner: Underwriting team.

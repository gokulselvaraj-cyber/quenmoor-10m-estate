# Baltic Cargo Recovery

Finance reconciles the baltic cargo recovery totals against the ledger at the end of each period.
Underwriting authority limits apply to the baltic cargo recovery; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| cargo ref | str | 16 |
| port of discharge | str | 5 |
| currency code | code | 3 |
| voyage ref | str | 16 |
| sum insured | dec | 15 |
| container count | int | 5 |
| gross weight kg | dec | 11 |
| broker ref | str | 14 |
| created by | str | 12 |
| gross amount | dec | 15 |

Owner: Finance team.

# Baltic Storage Excess

Underwriting authority limits apply to the baltic storage excess; amounts above the limit go to a referral queue.
Finance reconciles the baltic storage excess totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| storage ref | str | 16 |
| surveyor ref | str | 12 |
| quantity | int | 9 |
| rate pct | dec | 7 |
| line count | int | 5 |
| port of discharge | str | 5 |
| broker ref | str | 14 |
| gross amount | dec | 15 |
| port of loading | str | 5 |
| tax amount | dec | 13 |
| voyage ref | str | 16 |

Owner: Underwriting team.

# Nordic Storage Certificate

Underwriting authority limits apply to the nordic storage certificate; amounts above the limit go to a referral queue.
Finance reconciles the nordic storage certificate totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| storage ref | str | 10 |
| created by | str | 12 |
| rate pct | dec | 7 |
| gross amount | dec | 15 |
| port of discharge | str | 5 |
| status code | code | 3 |
| quantity | int | 9 |
| country code | code | 2 |
| effective date | date | 8 |

Owner: Underwriting team.

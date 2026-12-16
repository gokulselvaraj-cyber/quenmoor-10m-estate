# Baltic Broker Cession

Underwriting authority limits apply to the baltic broker cession; amounts above the limit go to a referral queue.
Finance reconciles the baltic broker cession totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| broker ref | str | 10 |
| container count | int | 5 |
| status code | code | 3 |
| insured name | str | 60 |
| rate pct | dec | 7 |
| cancelled flag | bool | 1 |
| tax amount | dec | 13 |
| quantity | int | 9 |

Owner: Reinsurance team.

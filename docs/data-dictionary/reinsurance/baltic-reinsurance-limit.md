# Baltic Reinsurance Limit

Finance reconciles the baltic reinsurance limit totals against the ledger at the end of each period.
Underwriting authority limits apply to the baltic reinsurance limit; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| reinsurance ref | str | 10 |
| effective date | date | 8 |
| treaty ref | str | 12 |
| created ts | ts | 26 |
| gross amount | dec | 15 |
| quantity | int | 9 |
| created by | str | 12 |
| cancelled flag | bool | 1 |
| port of loading | str | 5 |

Owner: Operations team.

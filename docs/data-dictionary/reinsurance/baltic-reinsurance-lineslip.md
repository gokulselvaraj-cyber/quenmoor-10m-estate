# Baltic Reinsurance Lineslip

Finance reconciles the baltic reinsurance lineslip totals against the ledger at the end of each period.
Underwriting authority limits apply to the baltic reinsurance lineslip; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| reinsurance ref | str | 16 |
| treaty ref | str | 12 |
| insured name | str | 60 |
| port of discharge | str | 5 |
| lien flag | bool | 1 |
| voyage ref | str | 16 |
| approved flag | bool | 1 |
| port of loading | str | 5 |
| currency code | code | 3 |
| effective date | date | 8 |
| priority | int | 3 |
| container count | int | 5 |

Owner: Operations team.

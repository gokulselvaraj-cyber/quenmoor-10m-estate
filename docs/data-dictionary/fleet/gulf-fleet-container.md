# Gulf Fleet Container

Finance reconciles the gulf fleet container totals against the ledger at the end of each period.
Underwriting authority limits apply to the gulf fleet container; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| fleet ref | str | 12 |
| voyage ref | str | 16 |
| port of loading | str | 5 |
| line count | int | 5 |
| sum insured | dec | 15 |
| container count | int | 5 |
| deductible amount | dec | 15 |
| country code | code | 2 |
| settlement date | date | 8 |

Owner: Operations team.

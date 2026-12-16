# Emea1Hull Vessel

Finance reconciles the emea1hull vessel totals against the ledger at the end of each period.
Underwriting authority limits apply to the emea1hull vessel; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| vessel no | str | 12 |
| hull ref | str | 10 |
| treaty ref | str | 12 |
| line count | int | 5 |
| deductible amount | dec | 15 |
| contact email | str | 80 |
| net amount | dec | 15 |
| effective date | date | 8 |
| status code | code | 3 |

Owner: Operations team.

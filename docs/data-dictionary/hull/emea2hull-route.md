# Emea2Hull Route

Finance reconciles the emea2hull route totals against the ledger at the end of each period.
Underwriting authority limits apply to the emea2hull route; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| hull ref | str | 12 |
| effective date | date | 8 |
| tax amount | dec | 13 |
| cargo class | code | 4 |
| container count | int | 5 |
| port of loading | str | 5 |
| priority | int | 3 |
| treaty ref | str | 12 |
| broker ref | str | 14 |
| currency code | code | 3 |
| lien flag | bool | 1 |
| sum insured | dec | 15 |
| status code | code | 3 |

Owner: Operations team.

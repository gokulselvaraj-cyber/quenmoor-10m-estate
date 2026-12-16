# Levant Transit Limit

Underwriting authority limits apply to the levant transit limit; amounts above the limit go to a referral queue.
Finance reconciles the levant transit limit totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| transit ref | str | 12 |
| currency code | code | 3 |
| gross weight kg | dec | 11 |
| cargo class | code | 4 |
| line count | int | 5 |
| sum insured | dec | 15 |
| status code | code | 3 |
| port of loading | str | 5 |
| effective date | date | 8 |
| expiry date | date | 8 |
| broker ref | str | 14 |

Owner: Underwriting team.

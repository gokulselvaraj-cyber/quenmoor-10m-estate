# Iberia1Cargo Limit

Underwriting authority limits apply to the iberia1cargo limit; amounts above the limit go to a referral queue.
Finance reconciles the iberia1cargo limit totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| cargo ref | str | 10 |
| priority | int | 3 |
| country code | code | 2 |
| effective date | date | 8 |
| quantity | int | 9 |
| net amount | dec | 15 |
| expiry date | date | 8 |
| created by | str | 12 |
| gross amount | dec | 15 |
| broker ref | str | 14 |
| port of loading | str | 5 |
| updated ts | ts | 26 |

Owner: Underwriting team.

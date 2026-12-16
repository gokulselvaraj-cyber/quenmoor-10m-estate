# Apac Offshore Limit

Finance reconciles the apac offshore limit totals against the ledger at the end of each period.
Underwriting authority limits apply to the apac offshore limit; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| offshore ref | str | 16 |
| settlement date | date | 8 |
| gross weight kg | dec | 11 |
| insured name | str | 60 |
| voyage ref | str | 16 |
| effective date | date | 8 |
| peril code | code | 4 |
| port of loading | str | 5 |
| created by | str | 12 |

Owner: Underwriting team.

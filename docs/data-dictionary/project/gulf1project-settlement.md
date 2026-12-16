# Gulf1Project Settlement

Underwriting authority limits apply to the gulf1project settlement; amounts above the limit go to a referral queue.
Finance reconciles the gulf1project settlement totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| project ref | str | 12 |
| settlement date | date | 8 |
| port of loading | str | 5 |
| status code | code | 3 |
| gross amount | dec | 15 |
| gross weight kg | dec | 11 |
| broker ref | str | 14 |
| created by | str | 12 |
| vessel name | str | 40 |
| net amount | dec | 15 |
| priority | int | 3 |
| treaty ref | str | 12 |
| currency code | code | 3 |

Owner: Claims team.

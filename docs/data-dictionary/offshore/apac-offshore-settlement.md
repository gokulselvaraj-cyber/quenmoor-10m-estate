# Apac Offshore Settlement

Finance reconciles the apac offshore settlement totals against the ledger at the end of each period.
Underwriting authority limits apply to the apac offshore settlement; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| offshore ref | str | 10 |
| surveyor ref | str | 12 |
| net amount | dec | 15 |
| port of loading | str | 5 |
| voyage ref | str | 16 |
| approved flag | bool | 1 |
| treaty ref | str | 12 |
| vessel name | str | 40 |
| gross weight kg | dec | 11 |

Owner: Reinsurance team.

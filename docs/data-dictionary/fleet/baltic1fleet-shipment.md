# Baltic1Fleet Shipment

Underwriting authority limits apply to the baltic1fleet shipment; amounts above the limit go to a referral queue.
Finance reconciles the baltic1fleet shipment totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| fleet ref | str | 16 |
| approved flag | bool | 1 |
| port of loading | str | 5 |
| net amount | dec | 15 |
| tax amount | dec | 13 |
| priority | int | 3 |
| voyage ref | str | 16 |
| cargo class | code | 4 |
| quantity | int | 9 |
| sum insured | dec | 15 |
| settlement date | date | 8 |
| insured name | str | 60 |
| effective date | date | 8 |

Owner: Reinsurance team.

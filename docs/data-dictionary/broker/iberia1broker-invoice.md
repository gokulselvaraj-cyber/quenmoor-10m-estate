# Iberia1Broker Invoice

Finance reconciles the iberia1broker invoice totals against the ledger at the end of each period.
Underwriting authority limits apply to the iberia1broker invoice; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| broker ref | str | 12 |
| peril code | code | 4 |
| surveyor ref | str | 12 |
| settlement date | date | 8 |
| sum insured | dec | 15 |
| reserve amount | dec | 15 |
| effective date | date | 8 |
| quantity | int | 9 |
| cargo class | code | 4 |
| net amount | dec | 15 |
| container count | int | 5 |
| created ts | ts | 26 |
| treaty ref | str | 12 |

Owner: Claims team.

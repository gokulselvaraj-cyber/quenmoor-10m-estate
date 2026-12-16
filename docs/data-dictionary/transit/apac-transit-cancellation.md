# Apac Transit Cancellation

Finance reconciles the apac transit cancellation totals against the ledger at the end of each period.
Underwriting authority limits apply to the apac transit cancellation; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| cancellation no | str | 12 |
| transit ref | str | 10 |
| created ts | ts | 26 |
| sum insured | dec | 15 |
| gross weight kg | dec | 11 |
| cancelled flag | bool | 1 |
| broker ref | str | 14 |
| settlement date | date | 8 |
| priority | int | 3 |
| lien flag | bool | 1 |
| deductible amount | dec | 15 |
| effective date | date | 8 |
| created by | str | 12 |

Owner: Claims team.

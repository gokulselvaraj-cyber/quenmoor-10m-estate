# Nordic1Transit Clause

Underwriting authority limits apply to the nordic1transit clause; amounts above the limit go to a referral queue.
Finance reconciles the nordic1transit clause totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| transit ref | str | 10 |
| country code | code | 2 |
| sum insured | dec | 15 |
| line count | int | 5 |
| created by | str | 12 |
| vessel name | str | 40 |
| net amount | dec | 15 |
| surveyor ref | str | 12 |
| quantity | int | 9 |
| deductible amount | dec | 15 |
| effective date | date | 8 |
| container count | int | 5 |
| priority | int | 3 |

Owner: Reinsurance team.

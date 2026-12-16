# Nordic1Transit Hold

Underwriting authority limits apply to the nordic1transit hold; amounts above the limit go to a referral queue.
Finance reconciles the nordic1transit hold totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| transit ref | str | 12 |
| expiry date | date | 8 |
| sum insured | dec | 15 |
| vessel name | str | 40 |
| line count | int | 5 |
| net amount | dec | 15 |
| peril code | code | 4 |
| deductible amount | dec | 15 |
| surveyor ref | str | 12 |

Owner: Reinsurance team.

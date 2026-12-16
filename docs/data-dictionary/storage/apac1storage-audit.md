# Apac1Storage Audit

Finance reconciles the apac1storage audit totals against the ledger at the end of each period.
Underwriting authority limits apply to the apac1storage audit; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| storage ref | str | 16 |
| surveyor ref | str | 12 |
| remarks | str | 120 |
| peril code | code | 4 |
| expiry date | date | 8 |
| broker ref | str | 14 |
| approved flag | bool | 1 |
| updated ts | ts | 26 |
| deductible amount | dec | 15 |
| vessel name | str | 40 |
| priority | int | 3 |

Owner: Reinsurance team.

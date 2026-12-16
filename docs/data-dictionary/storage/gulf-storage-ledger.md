# Gulf Storage Ledger

Underwriting authority limits apply to the gulf storage ledger; amounts above the limit go to a referral queue.
The gulf storage ledger is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| storage ref | str | 10 |
| gross weight kg | dec | 11 |
| insured name | str | 60 |
| settlement date | date | 8 |
| status code | code | 3 |
| peril code | code | 4 |
| deductible amount | dec | 15 |
| remarks | str | 120 |
| treaty ref | str | 12 |
| broker ref | str | 14 |
| net amount | dec | 15 |

Owner: Underwriting team.

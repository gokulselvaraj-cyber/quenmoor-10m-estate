# Nordic Marine Retrocession

Underwriting authority limits apply to the nordic marine retrocession; amounts above the limit go to a referral queue.
The nordic marine retrocession is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| retrocession no | str | 12 |
| marine ref | str | 16 |
| deductible amount | dec | 15 |
| reserve amount | dec | 15 |
| currency code | code | 3 |
| contact email | str | 80 |
| cargo class | code | 4 |
| gross weight kg | dec | 11 |
| sum insured | dec | 15 |
| port of loading | str | 5 |
| treaty ref | str | 12 |
| net amount | dec | 15 |

Owner: Reinsurance team.

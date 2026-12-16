# Gulf1Storage Rate

The gulf1storage rate is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the gulf1storage rate; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| storage ref | str | 12 |
| currency code | code | 3 |
| deductible amount | dec | 15 |
| port of loading | str | 5 |
| broker ref | str | 14 |
| priority | int | 3 |
| tax amount | dec | 13 |
| created by | str | 12 |
| vessel name | str | 40 |
| cancelled flag | bool | 1 |
| net amount | dec | 15 |

Owner: Reinsurance team.

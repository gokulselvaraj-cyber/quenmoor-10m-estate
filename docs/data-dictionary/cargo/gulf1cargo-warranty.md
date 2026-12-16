# Gulf1Cargo Warranty

Underwriting authority limits apply to the gulf1cargo warranty; amounts above the limit go to a referral queue.
The gulf1cargo warranty is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| warranty no | str | 12 |
| cargo ref | str | 10 |
| deductible amount | dec | 15 |
| remarks | str | 120 |
| created by | str | 12 |
| gross weight kg | dec | 11 |
| net amount | dec | 15 |
| lien flag | bool | 1 |
| port of discharge | str | 5 |
| broker ref | str | 14 |
| priority | int | 3 |
| expiry date | date | 8 |
| currency code | code | 3 |

Owner: Claims team.

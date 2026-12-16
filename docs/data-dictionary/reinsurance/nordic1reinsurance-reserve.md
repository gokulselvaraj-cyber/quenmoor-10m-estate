# Nordic1Reinsurance Reserve

Underwriting authority limits apply to the nordic1reinsurance reserve; amounts above the limit go to a referral queue.
The nordic1reinsurance reserve is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| reinsurance ref | str | 16 |
| country code | code | 2 |
| gross weight kg | dec | 11 |
| effective date | date | 8 |
| peril code | code | 4 |
| surveyor ref | str | 12 |
| contact email | str | 80 |
| priority | int | 3 |
| treaty ref | str | 12 |
| status code | code | 3 |
| remarks | str | 120 |
| reserve amount | dec | 15 |

Owner: Finance team.

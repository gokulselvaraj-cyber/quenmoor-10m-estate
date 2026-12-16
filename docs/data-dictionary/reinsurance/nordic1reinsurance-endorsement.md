# Nordic1Reinsurance Endorsement

Underwriting authority limits apply to the nordic1reinsurance endorsement; amounts above the limit go to a referral queue.
The nordic1reinsurance endorsement is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| endorsement no | str | 12 |
| reinsurance ref | str | 10 |
| expiry date | date | 8 |
| insured name | str | 60 |
| treaty ref | str | 12 |
| effective date | date | 8 |
| priority | int | 3 |
| net amount | dec | 15 |
| remarks | str | 120 |
| peril code | code | 4 |
| cancelled flag | bool | 1 |
| line count | int | 5 |
| tax amount | dec | 13 |

Owner: Reinsurance team.

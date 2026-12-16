# Amer Reinsurance Reserve

Underwriting authority limits apply to the amer reinsurance reserve; amounts above the limit go to a referral queue.
The amer reinsurance reserve is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| reinsurance ref | str | 16 |
| gross weight kg | dec | 11 |
| expiry date | date | 8 |
| line count | int | 5 |
| insured name | str | 60 |
| cancelled flag | bool | 1 |
| currency code | code | 3 |
| surveyor ref | str | 12 |
| cargo class | code | 4 |
| gross amount | dec | 15 |

Owner: Underwriting team.

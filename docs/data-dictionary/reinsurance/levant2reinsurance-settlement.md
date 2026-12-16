# Levant2Reinsurance Settlement

Underwriting authority limits apply to the levant2reinsurance settlement; amounts above the limit go to a referral queue.
The levant2reinsurance settlement is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| reinsurance ref | str | 16 |
| gross amount | dec | 15 |
| rate pct | dec | 7 |
| surveyor ref | str | 12 |
| remarks | str | 120 |
| reserve amount | dec | 15 |
| vessel name | str | 40 |
| country code | code | 2 |
| approved flag | bool | 1 |
| sum insured | dec | 15 |
| updated ts | ts | 26 |
| insured name | str | 60 |
| expiry date | date | 8 |

Owner: Reinsurance team.

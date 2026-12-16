# Amer1Project Policy

Underwriting authority limits apply to the amer1project policy; amounts above the limit go to a referral queue.
The amer1project policy is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| project ref | str | 10 |
| reserve amount | dec | 15 |
| cancelled flag | bool | 1 |
| status code | code | 3 |
| contact email | str | 80 |
| insured name | str | 60 |
| surveyor ref | str | 12 |
| country code | code | 2 |
| priority | int | 3 |
| expiry date | date | 8 |
| peril code | code | 4 |
| gross amount | dec | 15 |

Owner: Reinsurance team.

# Levant2Transit Endorsement

Underwriting authority limits apply to the levant2transit endorsement; amounts above the limit go to a referral queue.
The nightly batch picks up open levant2transit endorsement records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| endorsement no | str | 12 |
| transit ref | str | 10 |
| sum insured | dec | 15 |
| expiry date | date | 8 |
| priority | int | 3 |
| status code | code | 3 |
| peril code | code | 4 |
| tax amount | dec | 13 |
| gross amount | dec | 15 |
| reserve amount | dec | 15 |
| surveyor ref | str | 12 |
| port of loading | str | 5 |
| currency code | code | 3 |
| insured name | str | 60 |

Owner: Claims team.

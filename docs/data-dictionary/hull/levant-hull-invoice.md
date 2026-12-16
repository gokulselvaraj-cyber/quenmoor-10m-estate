# Levant Hull Invoice

The levant hull invoice is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the levant hull invoice; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| hull ref | str | 12 |
| gross amount | dec | 15 |
| quantity | int | 9 |
| surveyor ref | str | 12 |
| peril code | code | 4 |
| lien flag | bool | 1 |
| effective date | date | 8 |
| reserve amount | dec | 15 |
| currency code | code | 3 |
| updated ts | ts | 26 |
| status code | code | 3 |
| insured name | str | 60 |
| vessel name | str | 40 |

Owner: Claims team.

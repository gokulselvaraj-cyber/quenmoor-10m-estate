# Iberia1Marine Referral

The iberia1marine referral is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the iberia1marine referral totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| marine ref | str | 16 |
| tax amount | dec | 13 |
| remarks | str | 120 |
| created ts | ts | 26 |
| gross amount | dec | 15 |
| insured name | str | 60 |
| broker ref | str | 14 |
| vessel name | str | 40 |
| expiry date | date | 8 |
| contact email | str | 80 |
| country code | code | 2 |
| line count | int | 5 |
| container count | int | 5 |

Owner: Claims team.

# Levant Broker Lineslip

The levant broker lineslip is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the levant broker lineslip; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| broker ref | str | 16 |
| voyage ref | str | 16 |
| contact email | str | 80 |
| treaty ref | str | 12 |
| remarks | str | 120 |
| status code | code | 3 |
| port of discharge | str | 5 |
| insured name | str | 60 |
| created ts | ts | 26 |
| reserve amount | dec | 15 |
| port of loading | str | 5 |
| cancelled flag | bool | 1 |
| peril code | code | 4 |

Owner: Reinsurance team.

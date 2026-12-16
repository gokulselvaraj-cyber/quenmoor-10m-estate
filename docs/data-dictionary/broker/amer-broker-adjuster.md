# Amer Broker Adjuster

Underwriting authority limits apply to the amer broker adjuster; amounts above the limit go to a referral queue.
The amer broker adjuster is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| adjuster no | str | 12 |
| broker ref | str | 10 |
| vessel name | str | 40 |
| created by | str | 12 |
| insured name | str | 60 |
| currency code | code | 3 |
| country code | code | 2 |
| lien flag | bool | 1 |
| status code | code | 3 |
| remarks | str | 120 |
| peril code | code | 4 |
| port of discharge | str | 5 |
| line count | int | 5 |
| reserve amount | dec | 15 |

Owner: Underwriting team.

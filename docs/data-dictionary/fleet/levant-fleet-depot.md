# Levant Fleet Depot

Underwriting authority limits apply to the levant fleet depot; amounts above the limit go to a referral queue.
The levant fleet depot is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| fleet ref | str | 16 |
| reserve amount | dec | 15 |
| port of discharge | str | 5 |
| remarks | str | 120 |
| surveyor ref | str | 12 |
| contact email | str | 80 |
| created by | str | 12 |
| expiry date | date | 8 |
| created ts | ts | 26 |
| insured name | str | 60 |
| broker ref | str | 14 |
| container count | int | 5 |

Owner: Operations team.

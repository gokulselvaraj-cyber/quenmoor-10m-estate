# Iberia1Fleet Cession

Underwriting authority limits apply to the iberia1fleet cession; amounts above the limit go to a referral queue.
The iberia1fleet cession is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| fleet ref | str | 12 |
| reserve amount | dec | 15 |
| net amount | dec | 15 |
| peril code | code | 4 |
| port of discharge | str | 5 |
| treaty ref | str | 12 |
| effective date | date | 8 |
| lien flag | bool | 1 |
| status code | code | 3 |
| vessel name | str | 40 |
| broker ref | str | 14 |
| created by | str | 12 |

Owner: Claims team.

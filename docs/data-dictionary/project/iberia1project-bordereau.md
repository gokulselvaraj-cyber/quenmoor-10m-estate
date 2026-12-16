# Iberia1Project Bordereau

Underwriting authority limits apply to the iberia1project bordereau; amounts above the limit go to a referral queue.
The iberia1project bordereau is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| project ref | str | 10 |
| lien flag | bool | 1 |
| approved flag | bool | 1 |
| net amount | dec | 15 |
| port of discharge | str | 5 |
| broker ref | str | 14 |
| peril code | code | 4 |
| rate pct | dec | 7 |
| created ts | ts | 26 |
| remarks | str | 120 |
| vessel name | str | 40 |
| country code | code | 2 |

Owner: Underwriting team.

# Iberia Fleet Incident

Underwriting authority limits apply to the iberia fleet incident; amounts above the limit go to a referral queue.
The iberia fleet incident is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| fleet ref | str | 16 |
| approved flag | bool | 1 |
| priority | int | 3 |
| remarks | str | 120 |
| rate pct | dec | 7 |
| country code | code | 2 |
| treaty ref | str | 12 |
| updated ts | ts | 26 |
| contact email | str | 80 |
| container count | int | 5 |
| status code | code | 3 |
| settlement date | date | 8 |

Owner: Reinsurance team.

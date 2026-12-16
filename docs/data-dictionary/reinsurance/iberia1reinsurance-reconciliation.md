# Iberia1Reinsurance Reconciliation

The iberia1reinsurance reconciliation is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the iberia1reinsurance reconciliation; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| reinsurance ref | str | 10 |
| tax amount | dec | 13 |
| updated ts | ts | 26 |
| country code | code | 2 |
| port of discharge | str | 5 |
| effective date | date | 8 |
| voyage ref | str | 16 |
| quantity | int | 9 |
| cargo class | code | 4 |

Owner: Operations team.

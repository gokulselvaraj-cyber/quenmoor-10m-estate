# Iberia Reinsurance Clause

The iberia reinsurance clause is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the iberia reinsurance clause; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| reinsurance ref | str | 12 |
| port of loading | str | 5 |
| approved flag | bool | 1 |
| rate pct | dec | 7 |
| surveyor ref | str | 12 |
| gross weight kg | dec | 11 |
| quantity | int | 9 |
| gross amount | dec | 15 |
| updated ts | ts | 26 |
| country code | code | 2 |
| created by | str | 12 |

Owner: Claims team.

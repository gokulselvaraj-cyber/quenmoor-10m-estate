# Amer1Liability Port

The amer1liability port is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open amer1liability port records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| liability ref | str | 16 |
| priority | int | 3 |
| port of loading | str | 5 |
| tax amount | dec | 13 |
| container count | int | 5 |
| deductible amount | dec | 15 |
| effective date | date | 8 |
| rate pct | dec | 7 |
| quantity | int | 9 |
| vessel name | str | 40 |
| updated ts | ts | 26 |
| net amount | dec | 15 |
| created ts | ts | 26 |

Owner: Claims team.

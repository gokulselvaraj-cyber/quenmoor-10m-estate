# Iberia Liability Reserve

The iberia liability reserve is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a iberia liability reserve is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| liability ref | str | 16 |
| deductible amount | dec | 15 |
| updated ts | ts | 26 |
| country code | code | 2 |
| remarks | str | 120 |
| broker ref | str | 14 |
| container count | int | 5 |
| net amount | dec | 15 |
| effective date | date | 8 |

Owner: Operations team.

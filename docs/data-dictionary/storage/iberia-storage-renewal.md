# Iberia Storage Renewal

Every change to a iberia storage renewal is written to the audit table with the user id and a timestamp.
The iberia storage renewal is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| renewal no | str | 12 |
| storage ref | str | 12 |
| quantity | int | 9 |
| net amount | dec | 15 |
| rate pct | dec | 7 |
| voyage ref | str | 16 |
| broker ref | str | 14 |
| currency code | code | 3 |
| created by | str | 12 |
| effective date | date | 8 |
| vessel name | str | 40 |
| port of loading | str | 5 |
| reserve amount | dec | 15 |
| priority | int | 3 |

Owner: Reinsurance team.

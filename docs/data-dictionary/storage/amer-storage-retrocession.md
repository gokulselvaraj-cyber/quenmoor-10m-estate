# Amer Storage Retrocession

Every change to a amer storage retrocession is written to the audit table with the user id and a timestamp.
Every change to a amer storage retrocession is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| retrocession no | str | 12 |
| storage ref | str | 10 |
| broker ref | str | 14 |
| expiry date | date | 8 |
| currency code | code | 3 |
| country code | code | 2 |
| port of loading | str | 5 |
| created by | str | 12 |
| treaty ref | str | 12 |
| reserve amount | dec | 15 |
| peril code | code | 4 |
| rate pct | dec | 7 |
| container count | int | 5 |
| sum insured | dec | 15 |

Owner: Operations team.

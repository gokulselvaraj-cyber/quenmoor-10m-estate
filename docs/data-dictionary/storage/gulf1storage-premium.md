# Gulf1Storage Premium

Every change to a gulf1storage premium is written to the audit table with the user id and a timestamp.
The gulf1storage premium is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| premium no | str | 12 |
| storage ref | str | 12 |
| port of loading | str | 5 |
| rate pct | dec | 7 |
| voyage ref | str | 16 |
| quantity | int | 9 |
| sum insured | dec | 15 |
| status code | code | 3 |
| settlement date | date | 8 |
| treaty ref | str | 12 |
| gross amount | dec | 15 |
| broker ref | str | 14 |
| port of discharge | str | 5 |

Owner: Reinsurance team.

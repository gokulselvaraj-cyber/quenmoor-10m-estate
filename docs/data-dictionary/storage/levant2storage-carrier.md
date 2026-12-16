# Levant2Storage Carrier

Every change to a levant2storage carrier is written to the audit table with the user id and a timestamp.
Every change to a levant2storage carrier is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| storage ref | str | 10 |
| rate pct | dec | 7 |
| cargo class | code | 4 |
| quantity | int | 9 |
| treaty ref | str | 12 |
| peril code | code | 4 |
| settlement date | date | 8 |
| broker ref | str | 14 |

Owner: Reinsurance team.

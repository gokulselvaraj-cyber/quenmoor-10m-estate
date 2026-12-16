# Apac Storage Carrier

The apac storage carrier is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a apac storage carrier is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| storage ref | str | 10 |
| reserve amount | dec | 15 |
| remarks | str | 120 |
| country code | code | 2 |
| gross weight kg | dec | 11 |
| gross amount | dec | 15 |
| treaty ref | str | 12 |
| rate pct | dec | 7 |
| cancelled flag | bool | 1 |
| line count | int | 5 |
| peril code | code | 4 |
| vessel name | str | 40 |
| tax amount | dec | 13 |

Owner: Reinsurance team.

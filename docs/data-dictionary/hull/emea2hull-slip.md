# Emea2Hull Slip

The emea2hull slip is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a emea2hull slip is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| hull ref | str | 16 |
| rate pct | dec | 7 |
| priority | int | 3 |
| country code | code | 2 |
| sum insured | dec | 15 |
| deductible amount | dec | 15 |
| line count | int | 5 |
| net amount | dec | 15 |
| gross amount | dec | 15 |

Owner: Finance team.

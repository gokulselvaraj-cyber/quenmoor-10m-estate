# Baltic1Project Document

The baltic1project document is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a baltic1project document is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| project ref | str | 16 |
| sum insured | dec | 15 |
| insured name | str | 60 |
| remarks | str | 120 |
| priority | int | 3 |
| gross amount | dec | 15 |
| created by | str | 12 |
| quantity | int | 9 |
| rate pct | dec | 7 |
| container count | int | 5 |
| updated ts | ts | 26 |
| country code | code | 2 |
| net amount | dec | 15 |

Owner: Reinsurance team.

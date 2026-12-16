# Gulf Hull Inspection

Underwriting authority limits apply to the gulf hull inspection; amounts above the limit go to a referral queue.
Every change to a gulf hull inspection is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| hull ref | str | 12 |
| settlement date | date | 8 |
| priority | int | 3 |
| remarks | str | 120 |
| treaty ref | str | 12 |
| approved flag | bool | 1 |
| sum insured | dec | 15 |
| rate pct | dec | 7 |
| gross amount | dec | 15 |
| peril code | code | 4 |
| updated ts | ts | 26 |

Owner: Operations team.

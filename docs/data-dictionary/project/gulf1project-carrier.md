# Gulf1Project Carrier

Every change to a gulf1project carrier is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the gulf1project carrier; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| project ref | str | 12 |
| updated ts | ts | 26 |
| effective date | date | 8 |
| voyage ref | str | 16 |
| created ts | ts | 26 |
| line count | int | 5 |
| rate pct | dec | 7 |
| priority | int | 3 |
| sum insured | dec | 15 |
| cargo class | code | 4 |
| net amount | dec | 15 |
| settlement date | date | 8 |

Owner: Operations team.

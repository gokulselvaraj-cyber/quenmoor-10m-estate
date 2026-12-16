# Baltic Storage Condition

Every change to a baltic storage condition is written to the audit table with the user id and a timestamp.
Every change to a baltic storage condition is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| storage ref | str | 10 |
| status code | code | 3 |
| broker ref | str | 14 |
| settlement date | date | 8 |
| contact email | str | 80 |
| expiry date | date | 8 |
| net amount | dec | 15 |
| surveyor ref | str | 12 |

Owner: Claims team.

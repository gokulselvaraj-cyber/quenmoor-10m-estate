# Baltic1Fleet Commission

Every change to a baltic1fleet commission is written to the audit table with the user id and a timestamp.
Every change to a baltic1fleet commission is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| commission no | str | 12 |
| fleet ref | str | 10 |
| insured name | str | 60 |
| contact email | str | 80 |
| status code | code | 3 |
| approved flag | bool | 1 |
| cancelled flag | bool | 1 |
| priority | int | 3 |
| net amount | dec | 15 |
| cargo class | code | 4 |
| peril code | code | 4 |
| port of loading | str | 5 |
| broker ref | str | 14 |

Owner: Claims team.

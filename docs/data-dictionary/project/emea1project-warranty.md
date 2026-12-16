# Emea1Project Warranty

Every change to a emea1project warranty is written to the audit table with the user id and a timestamp.
The emea1project warranty is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| warranty no | str | 12 |
| project ref | str | 12 |
| vessel name | str | 40 |
| status code | code | 3 |
| gross weight kg | dec | 11 |
| net amount | dec | 15 |
| surveyor ref | str | 12 |
| created by | str | 12 |
| expiry date | date | 8 |
| peril code | code | 4 |
| insured name | str | 60 |
| tax amount | dec | 13 |
| country code | code | 2 |
| priority | int | 3 |

Owner: Claims team.

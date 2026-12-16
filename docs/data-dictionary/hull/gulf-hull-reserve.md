# Gulf Hull Reserve

The nightly batch picks up open gulf hull reserve records and carries them into the bordereau extract.
Every change to a gulf hull reserve is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| hull ref | str | 10 |
| port of loading | str | 5 |
| approved flag | bool | 1 |
| gross weight kg | dec | 11 |
| line count | int | 5 |
| peril code | code | 4 |
| net amount | dec | 15 |
| broker ref | str | 14 |
| expiry date | date | 8 |
| priority | int | 3 |
| quantity | int | 9 |
| settlement date | date | 8 |
| insured name | str | 60 |

Owner: Operations team.

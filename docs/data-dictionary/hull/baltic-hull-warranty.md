# Baltic Hull Warranty

Every change to a baltic hull warranty is written to the audit table with the user id and a timestamp.
The nightly batch picks up open baltic hull warranty records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| warranty no | str | 12 |
| hull ref | str | 10 |
| line count | int | 5 |
| surveyor ref | str | 12 |
| treaty ref | str | 12 |
| cargo class | code | 4 |
| quantity | int | 9 |
| voyage ref | str | 16 |
| peril code | code | 4 |
| currency code | code | 3 |
| status code | code | 3 |
| reserve amount | dec | 15 |
| settlement date | date | 8 |
| country code | code | 2 |

Owner: Claims team.

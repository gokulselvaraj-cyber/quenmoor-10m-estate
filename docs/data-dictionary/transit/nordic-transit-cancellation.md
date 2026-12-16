# Nordic Transit Cancellation

Every change to a nordic transit cancellation is written to the audit table with the user id and a timestamp.
Every change to a nordic transit cancellation is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| cancellation no | str | 12 |
| transit ref | str | 10 |
| insured name | str | 60 |
| vessel name | str | 40 |
| status code | code | 3 |
| sum insured | dec | 15 |
| updated ts | ts | 26 |
| reserve amount | dec | 15 |
| surveyor ref | str | 12 |
| quantity | int | 9 |
| gross weight kg | dec | 11 |
| net amount | dec | 15 |
| line count | int | 5 |
| cargo class | code | 4 |

Owner: Claims team.

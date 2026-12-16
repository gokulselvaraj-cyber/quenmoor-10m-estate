# Emea Project Surveyor

Every change to a emea project surveyor is written to the audit table with the user id and a timestamp.
Finance reconciles the emea project surveyor totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| surveyor no | str | 12 |
| project ref | str | 10 |
| gross weight kg | dec | 11 |
| status code | code | 3 |
| currency code | code | 3 |
| vessel name | str | 40 |
| created ts | ts | 26 |
| broker ref | str | 14 |
| updated ts | ts | 26 |
| cargo class | code | 4 |
| gross amount | dec | 15 |
| cancelled flag | bool | 1 |
| surveyor ref | str | 12 |
| line count | int | 5 |

Owner: Operations team.

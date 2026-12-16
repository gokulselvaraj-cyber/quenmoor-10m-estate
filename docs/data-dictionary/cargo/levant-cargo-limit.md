# Levant Cargo Limit

Every change to a levant cargo limit is written to the audit table with the user id and a timestamp.
Every change to a levant cargo limit is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| cargo ref | str | 10 |
| voyage ref | str | 16 |
| cancelled flag | bool | 1 |
| contact email | str | 80 |
| surveyor ref | str | 12 |
| updated ts | ts | 26 |
| currency code | code | 3 |
| line count | int | 5 |
| created by | str | 12 |
| net amount | dec | 15 |
| expiry date | date | 8 |

Owner: Underwriting team.

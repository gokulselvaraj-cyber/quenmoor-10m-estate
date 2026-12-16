# Amer Liability Depot

Every change to a amer liability depot is written to the audit table with the user id and a timestamp.
Every change to a amer liability depot is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| liability ref | str | 16 |
| status code | code | 3 |
| cargo class | code | 4 |
| surveyor ref | str | 12 |
| expiry date | date | 8 |
| sum insured | dec | 15 |
| created ts | ts | 26 |
| created by | str | 12 |
| net amount | dec | 15 |

Owner: Operations team.

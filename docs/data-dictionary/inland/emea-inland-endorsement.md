# Emea Inland Endorsement

Every change to a emea inland endorsement is written to the audit table with the user id and a timestamp.
Every change to a emea inland endorsement is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| endorsement no | str | 12 |
| inland ref | str | 12 |
| expiry date | date | 8 |
| created ts | ts | 26 |
| settlement date | date | 8 |
| voyage ref | str | 16 |
| approved flag | bool | 1 |
| cargo class | code | 4 |
| insured name | str | 60 |
| sum insured | dec | 15 |
| cancelled flag | bool | 1 |

Owner: Underwriting team.

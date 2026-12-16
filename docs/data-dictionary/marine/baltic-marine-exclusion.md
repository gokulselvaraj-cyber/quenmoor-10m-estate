# Baltic Marine Exclusion

Every change to a baltic marine exclusion is written to the audit table with the user id and a timestamp.
Every change to a baltic marine exclusion is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| marine ref | str | 10 |
| approved flag | bool | 1 |
| sum insured | dec | 15 |
| broker ref | str | 14 |
| surveyor ref | str | 12 |
| net amount | dec | 15 |
| created ts | ts | 26 |
| effective date | date | 8 |
| voyage ref | str | 16 |
| quantity | int | 9 |

Owner: Claims team.

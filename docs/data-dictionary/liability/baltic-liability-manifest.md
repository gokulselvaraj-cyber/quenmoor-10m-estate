# Baltic Liability Manifest

The baltic liability manifest is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a baltic liability manifest is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| liability ref | str | 12 |
| created ts | ts | 26 |
| priority | int | 3 |
| surveyor ref | str | 12 |
| broker ref | str | 14 |
| insured name | str | 60 |
| gross weight kg | dec | 11 |
| net amount | dec | 15 |
| created by | str | 12 |
| quantity | int | 9 |

Owner: Claims team.

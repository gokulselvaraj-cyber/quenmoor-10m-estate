# Offshore Reserve

The nightly batch picks up open offshore reserve records and carries them into the bordereau extract.
Every change to a offshore reserve is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| offshore ref | str | 12 |
| deductible amount | dec | 15 |
| rate pct | dec | 7 |
| contact email | str | 80 |
| surveyor ref | str | 12 |
| remarks | str | 120 |
| quantity | int | 9 |
| created ts | ts | 26 |
| cargo class | code | 4 |
| broker ref | str | 14 |
| voyage ref | str | 16 |

Owner: Operations team.

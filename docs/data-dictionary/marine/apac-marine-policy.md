# Apac Marine Policy

Every change to a apac marine policy is written to the audit table with the user id and a timestamp.
The apac marine policy is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| marine ref | str | 16 |
| cancelled flag | bool | 1 |
| created by | str | 12 |
| tax amount | dec | 13 |
| treaty ref | str | 12 |
| rate pct | dec | 7 |
| line count | int | 5 |
| surveyor ref | str | 12 |
| broker ref | str | 14 |
| contact email | str | 80 |
| updated ts | ts | 26 |
| insured name | str | 60 |
| gross weight kg | dec | 11 |

Owner: Operations team.

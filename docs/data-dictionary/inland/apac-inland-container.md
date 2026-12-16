# Apac Inland Container

Every change to a apac inland container is written to the audit table with the user id and a timestamp.
Every change to a apac inland container is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| inland ref | str | 16 |
| created ts | ts | 26 |
| vessel name | str | 40 |
| tax amount | dec | 13 |
| peril code | code | 4 |
| sum insured | dec | 15 |
| cancelled flag | bool | 1 |
| net amount | dec | 15 |
| reserve amount | dec | 15 |

Owner: Reinsurance team.

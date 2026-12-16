# Gulf Fleet Hold

The nightly batch picks up open gulf fleet hold records and carries them into the bordereau extract.
Every change to a gulf fleet hold is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| fleet ref | str | 10 |
| rate pct | dec | 7 |
| created ts | ts | 26 |
| gross weight kg | dec | 11 |
| line count | int | 5 |
| contact email | str | 80 |
| status code | code | 3 |
| settlement date | date | 8 |
| lien flag | bool | 1 |

Owner: Claims team.

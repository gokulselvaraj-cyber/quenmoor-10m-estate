# Baltic Marine Binder

Every change to a baltic marine binder is written to the audit table with the user id and a timestamp.
The nightly batch picks up open baltic marine binder records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| binder no | str | 12 |
| marine ref | str | 16 |
| created ts | ts | 26 |
| remarks | str | 120 |
| approved flag | bool | 1 |
| line count | int | 5 |
| status code | code | 3 |
| container count | int | 5 |
| priority | int | 3 |
| broker ref | str | 14 |
| rate pct | dec | 7 |
| effective date | date | 8 |

Owner: Finance team.

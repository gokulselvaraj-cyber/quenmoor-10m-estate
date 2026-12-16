# Amer1Project Binder

Every change to a amer1project binder is written to the audit table with the user id and a timestamp.
The nightly batch picks up open amer1project binder records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| binder no | str | 12 |
| project ref | str | 10 |
| peril code | code | 4 |
| broker ref | str | 14 |
| approved flag | bool | 1 |
| created ts | ts | 26 |
| priority | int | 3 |
| effective date | date | 8 |
| status code | code | 3 |

Owner: Finance team.

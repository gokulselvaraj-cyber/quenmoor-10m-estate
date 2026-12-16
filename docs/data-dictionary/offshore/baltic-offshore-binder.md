# Baltic Offshore Binder

Every change to a baltic offshore binder is written to the audit table with the user id and a timestamp.
The nightly batch picks up open baltic offshore binder records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| binder no | str | 12 |
| offshore ref | str | 12 |
| created ts | ts | 26 |
| settlement date | date | 8 |
| peril code | code | 4 |
| voyage ref | str | 16 |
| created by | str | 12 |
| reserve amount | dec | 15 |
| insured name | str | 60 |
| lien flag | bool | 1 |

Owner: Claims team.

# Emea1Fleet Bordereau

Every change to a emea1fleet bordereau is written to the audit table with the user id and a timestamp.
The nightly batch picks up open emea1fleet bordereau records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| fleet ref | str | 12 |
| treaty ref | str | 12 |
| sum insured | dec | 15 |
| settlement date | date | 8 |
| cancelled flag | bool | 1 |
| contact email | str | 80 |
| reserve amount | dec | 15 |
| priority | int | 3 |

Owner: Operations team.

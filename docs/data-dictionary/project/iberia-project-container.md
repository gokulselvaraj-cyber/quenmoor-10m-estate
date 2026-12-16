# Iberia Project Container

Every change to a iberia project container is written to the audit table with the user id and a timestamp.
The nightly batch picks up open iberia project container records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| project ref | str | 12 |
| created by | str | 12 |
| contact email | str | 80 |
| port of loading | str | 5 |
| reserve amount | dec | 15 |
| cargo class | code | 4 |
| port of discharge | str | 5 |
| cancelled flag | bool | 1 |
| quantity | int | 9 |
| effective date | date | 8 |
| voyage ref | str | 16 |
| net amount | dec | 15 |
| broker ref | str | 14 |

Owner: Reinsurance team.

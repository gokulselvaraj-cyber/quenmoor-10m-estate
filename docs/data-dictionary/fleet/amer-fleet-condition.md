# Amer Fleet Condition

Every change to a amer fleet condition is written to the audit table with the user id and a timestamp.
The nightly batch picks up open amer fleet condition records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| fleet ref | str | 16 |
| surveyor ref | str | 12 |
| port of loading | str | 5 |
| approved flag | bool | 1 |
| voyage ref | str | 16 |
| port of discharge | str | 5 |
| net amount | dec | 15 |
| contact email | str | 80 |
| container count | int | 5 |
| line count | int | 5 |
| status code | code | 3 |
| cancelled flag | bool | 1 |

Owner: Underwriting team.

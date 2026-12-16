# Gulf1Transit Port

Every change to a gulf1transit port is written to the audit table with the user id and a timestamp.
The nightly batch picks up open gulf1transit port records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| transit ref | str | 10 |
| line count | int | 5 |
| cargo class | code | 4 |
| voyage ref | str | 16 |
| insured name | str | 60 |
| approved flag | bool | 1 |
| reserve amount | dec | 15 |
| port of discharge | str | 5 |

Owner: Underwriting team.

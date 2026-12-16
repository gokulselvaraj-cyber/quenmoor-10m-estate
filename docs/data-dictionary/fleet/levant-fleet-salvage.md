# Levant Fleet Salvage

The nightly batch picks up open levant fleet salvage records and carries them into the bordereau extract.
Every change to a levant fleet salvage is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| salvage no | str | 12 |
| fleet ref | str | 16 |
| cargo class | code | 4 |
| priority | int | 3 |
| created by | str | 12 |
| port of discharge | str | 5 |
| status code | code | 3 |
| container count | int | 5 |
| surveyor ref | str | 12 |

Owner: Reinsurance team.

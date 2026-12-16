# Levant2Transit Voyage

The levant2transit voyage is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open levant2transit voyage records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| voyage no | str | 12 |
| transit ref | str | 12 |
| gross amount | dec | 15 |
| line count | int | 5 |
| net amount | dec | 15 |
| treaty ref | str | 12 |
| created by | str | 12 |
| insured name | str | 60 |
| vessel name | str | 40 |
| cancelled flag | bool | 1 |
| container count | int | 5 |
| port of loading | str | 5 |

Owner: Operations team.

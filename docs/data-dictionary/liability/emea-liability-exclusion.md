# Emea Liability Exclusion

The nightly batch picks up open emea liability exclusion records and carries them into the bordereau extract.
Every change to a emea liability exclusion is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| liability ref | str | 16 |
| reserve amount | dec | 15 |
| cargo class | code | 4 |
| remarks | str | 120 |
| surveyor ref | str | 12 |
| voyage ref | str | 16 |
| port of discharge | str | 5 |
| created ts | ts | 26 |

Owner: Underwriting team.

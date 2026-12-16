# Iberia Marine Cession

Every change to a iberia marine cession is written to the audit table with the user id and a timestamp.
The nightly batch picks up open iberia marine cession records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| marine ref | str | 16 |
| cargo class | code | 4 |
| voyage ref | str | 16 |
| surveyor ref | str | 12 |
| priority | int | 3 |
| broker ref | str | 14 |
| gross weight kg | dec | 11 |
| cancelled flag | bool | 1 |
| reserve amount | dec | 15 |
| lien flag | bool | 1 |
| net amount | dec | 15 |
| port of discharge | str | 5 |
| line count | int | 5 |

Owner: Underwriting team.

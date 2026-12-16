# Emea1Storage Incident

Every change to a emea1storage incident is written to the audit table with the user id and a timestamp.
The nightly batch picks up open emea1storage incident records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| storage ref | str | 10 |
| tax amount | dec | 13 |
| created ts | ts | 26 |
| surveyor ref | str | 12 |
| quantity | int | 9 |
| port of loading | str | 5 |
| cargo class | code | 4 |
| net amount | dec | 15 |
| port of discharge | str | 5 |
| voyage ref | str | 16 |
| effective date | date | 8 |

Owner: Underwriting team.

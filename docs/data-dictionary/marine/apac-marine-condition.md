# Apac Marine Condition

The nightly batch picks up open apac marine condition records and carries them into the bordereau extract.
Every change to a apac marine condition is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| marine ref | str | 12 |
| gross amount | dec | 15 |
| created by | str | 12 |
| surveyor ref | str | 12 |
| broker ref | str | 14 |
| voyage ref | str | 16 |
| remarks | str | 120 |
| approved flag | bool | 1 |
| cargo class | code | 4 |
| lien flag | bool | 1 |

Owner: Underwriting team.

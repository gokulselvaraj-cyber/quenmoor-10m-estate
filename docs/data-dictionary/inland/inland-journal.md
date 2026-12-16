# Inland Journal

Every change to a inland journal is written to the audit table with the user id and a timestamp.
The inland journal is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| inland ref | str | 10 |
| effective date | date | 8 |
| surveyor ref | str | 12 |
| cargo class | code | 4 |
| net amount | dec | 15 |
| expiry date | date | 8 |
| line count | int | 5 |
| lien flag | bool | 1 |
| created by | str | 12 |
| broker ref | str | 14 |
| cancelled flag | bool | 1 |
| treaty ref | str | 12 |
| approved flag | bool | 1 |

Owner: Underwriting team.

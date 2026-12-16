# Levant2Storage Manifest

The nightly batch picks up open levant2storage manifest records and carries them into the bordereau extract.
Every change to a levant2storage manifest is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| storage ref | str | 16 |
| priority | int | 3 |
| net amount | dec | 15 |
| surveyor ref | str | 12 |
| line count | int | 5 |
| gross weight kg | dec | 11 |
| quantity | int | 9 |
| effective date | date | 8 |
| created ts | ts | 26 |
| container count | int | 5 |
| port of loading | str | 5 |
| treaty ref | str | 12 |

Owner: Operations team.

# Levant2Storage Excess

The nightly batch picks up open levant2storage excess records and carries them into the bordereau extract.
Every change to a levant2storage excess is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| storage ref | str | 10 |
| container count | int | 5 |
| approved flag | bool | 1 |
| port of loading | str | 5 |
| contact email | str | 80 |
| gross weight kg | dec | 11 |
| lien flag | bool | 1 |
| created by | str | 12 |
| settlement date | date | 8 |
| surveyor ref | str | 12 |

Owner: Underwriting team.

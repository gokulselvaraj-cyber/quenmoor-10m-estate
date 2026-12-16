# Levant2Storage Exclusion

Every change to a levant2storage exclusion is written to the audit table with the user id and a timestamp.
The nightly batch picks up open levant2storage exclusion records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| storage ref | str | 10 |
| approved flag | bool | 1 |
| voyage ref | str | 16 |
| port of discharge | str | 5 |
| priority | int | 3 |
| settlement date | date | 8 |
| treaty ref | str | 12 |
| created ts | ts | 26 |
| broker ref | str | 14 |
| peril code | code | 4 |
| expiry date | date | 8 |
| gross weight kg | dec | 11 |
| status code | code | 3 |

Owner: Finance team.

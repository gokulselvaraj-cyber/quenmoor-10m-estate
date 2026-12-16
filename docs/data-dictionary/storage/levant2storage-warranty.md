# Levant2Storage Warranty

The nightly batch picks up open levant2storage warranty records and carries them into the bordereau extract.
Every change to a levant2storage warranty is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| warranty no | str | 12 |
| storage ref | str | 12 |
| surveyor ref | str | 12 |
| net amount | dec | 15 |
| port of discharge | str | 5 |
| rate pct | dec | 7 |
| approved flag | bool | 1 |
| cancelled flag | bool | 1 |
| port of loading | str | 5 |
| deductible amount | dec | 15 |
| gross amount | dec | 15 |

Owner: Operations team.

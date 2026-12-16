# Levant2Hull Manifest

Finance reconciles the levant2hull manifest totals against the ledger at the end of each period.
Every change to a levant2hull manifest is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| hull ref | str | 10 |
| reserve amount | dec | 15 |
| voyage ref | str | 16 |
| net amount | dec | 15 |
| status code | code | 3 |
| gross weight kg | dec | 11 |
| approved flag | bool | 1 |
| settlement date | date | 8 |
| created by | str | 12 |
| expiry date | date | 8 |
| surveyor ref | str | 12 |
| country code | code | 2 |

Owner: Reinsurance team.

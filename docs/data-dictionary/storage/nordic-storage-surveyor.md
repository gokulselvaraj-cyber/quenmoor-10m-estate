# Nordic Storage Surveyor

Every change to a nordic storage surveyor is written to the audit table with the user id and a timestamp.
Every change to a nordic storage surveyor is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| surveyor no | str | 12 |
| storage ref | str | 16 |
| peril code | code | 4 |
| gross amount | dec | 15 |
| lien flag | bool | 1 |
| deductible amount | dec | 15 |
| gross weight kg | dec | 11 |
| approved flag | bool | 1 |
| cancelled flag | bool | 1 |
| settlement date | date | 8 |
| tax amount | dec | 13 |

Owner: Claims team.

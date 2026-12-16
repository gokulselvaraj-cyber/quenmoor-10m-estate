# Levant2Storage Surveyor

The levant2storage surveyor is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a levant2storage surveyor is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| surveyor no | str | 12 |
| storage ref | str | 10 |
| effective date | date | 8 |
| treaty ref | str | 12 |
| lien flag | bool | 1 |
| rate pct | dec | 7 |
| peril code | code | 4 |
| gross weight kg | dec | 11 |
| gross amount | dec | 15 |
| contact email | str | 80 |
| currency code | code | 3 |
| quantity | int | 9 |
| broker ref | str | 14 |
| net amount | dec | 15 |

Owner: Operations team.

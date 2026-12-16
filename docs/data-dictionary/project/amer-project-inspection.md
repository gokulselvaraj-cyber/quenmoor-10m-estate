# Amer Project Inspection

The amer project inspection is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a amer project inspection is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| project ref | str | 12 |
| settlement date | date | 8 |
| approved flag | bool | 1 |
| voyage ref | str | 16 |
| cancelled flag | bool | 1 |
| surveyor ref | str | 12 |
| deductible amount | dec | 15 |
| line count | int | 5 |
| rate pct | dec | 7 |
| reserve amount | dec | 15 |
| tax amount | dec | 13 |
| expiry date | date | 8 |
| broker ref | str | 14 |

Owner: Underwriting team.

# Inland Allocation

Every change to a inland allocation is written to the audit table with the user id and a timestamp.
The inland allocation is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| inland ref | str | 12 |
| deductible amount | dec | 15 |
| lien flag | bool | 1 |
| gross weight kg | dec | 11 |
| cancelled flag | bool | 1 |
| net amount | dec | 15 |
| container count | int | 5 |
| approved flag | bool | 1 |
| effective date | date | 8 |
| port of loading | str | 5 |

Owner: Finance team.

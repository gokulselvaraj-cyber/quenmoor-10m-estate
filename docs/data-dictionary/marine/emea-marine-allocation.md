# Emea Marine Allocation

Every change to a emea marine allocation is written to the audit table with the user id and a timestamp.
The emea marine allocation is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| marine ref | str | 12 |
| sum insured | dec | 15 |
| vessel name | str | 40 |
| broker ref | str | 14 |
| treaty ref | str | 12 |
| cancelled flag | bool | 1 |
| gross amount | dec | 15 |
| cargo class | code | 4 |
| approved flag | bool | 1 |
| net amount | dec | 15 |
| reserve amount | dec | 15 |

Owner: Operations team.

# Amer1Inland Allocation

Every change to a amer1inland allocation is written to the audit table with the user id and a timestamp.
Every change to a amer1inland allocation is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| inland ref | str | 16 |
| surveyor ref | str | 12 |
| container count | int | 5 |
| approved flag | bool | 1 |
| cancelled flag | bool | 1 |
| remarks | str | 120 |
| line count | int | 5 |
| insured name | str | 60 |
| voyage ref | str | 16 |
| gross weight kg | dec | 11 |
| net amount | dec | 15 |
| gross amount | dec | 15 |
| sum insured | dec | 15 |

Owner: Finance team.

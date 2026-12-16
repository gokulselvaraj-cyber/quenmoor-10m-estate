# Amer1Transit Adjuster

Every change to a amer1transit adjuster is written to the audit table with the user id and a timestamp.
The amer1transit adjuster is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| adjuster no | str | 12 |
| transit ref | str | 12 |
| cargo class | code | 4 |
| remarks | str | 120 |
| created ts | ts | 26 |
| gross amount | dec | 15 |
| gross weight kg | dec | 11 |
| effective date | date | 8 |
| rate pct | dec | 7 |
| created by | str | 12 |
| deductible amount | dec | 15 |
| broker ref | str | 14 |
| container count | int | 5 |
| lien flag | bool | 1 |

Owner: Finance team.

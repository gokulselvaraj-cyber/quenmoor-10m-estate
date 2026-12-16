# Emea2Transit Allocation

Every change to a emea2transit allocation is written to the audit table with the user id and a timestamp.
Every change to a emea2transit allocation is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| transit ref | str | 10 |
| cargo class | code | 4 |
| settlement date | date | 8 |
| gross weight kg | dec | 11 |
| tax amount | dec | 13 |
| created by | str | 12 |
| broker ref | str | 14 |
| remarks | str | 120 |
| country code | code | 2 |
| rate pct | dec | 7 |
| lien flag | bool | 1 |
| status code | code | 3 |
| gross amount | dec | 15 |

Owner: Finance team.

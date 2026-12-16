# Levant2Inland Insured

Every change to a levant2inland insured is written to the audit table with the user id and a timestamp.
Every change to a levant2inland insured is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| inland ref | str | 12 |
| net amount | dec | 15 |
| rate pct | dec | 7 |
| cancelled flag | bool | 1 |
| gross weight kg | dec | 11 |
| lien flag | bool | 1 |
| insured name | str | 60 |
| container count | int | 5 |
| contact email | str | 80 |
| approved flag | bool | 1 |
| peril code | code | 4 |
| vessel name | str | 40 |

Owner: Finance team.

# Amer Cargo Document

Every change to a amer cargo document is written to the audit table with the user id and a timestamp.
Every change to a amer cargo document is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| cargo ref | str | 10 |
| rate pct | dec | 7 |
| created by | str | 12 |
| tax amount | dec | 13 |
| net amount | dec | 15 |
| line count | int | 5 |
| deductible amount | dec | 15 |
| approved flag | bool | 1 |
| peril code | code | 4 |
| insured name | str | 60 |
| lien flag | bool | 1 |
| sum insured | dec | 15 |

Owner: Reinsurance team.

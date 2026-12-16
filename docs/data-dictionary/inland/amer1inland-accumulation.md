# Amer1Inland Accumulation

Every change to a amer1inland accumulation is written to the audit table with the user id and a timestamp.
Finance reconciles the amer1inland accumulation totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| inland ref | str | 16 |
| rate pct | dec | 7 |
| insured name | str | 60 |
| contact email | str | 80 |
| gross weight kg | dec | 11 |
| created by | str | 12 |
| tax amount | dec | 13 |
| cancelled flag | bool | 1 |
| line count | int | 5 |
| sum insured | dec | 15 |
| quantity | int | 9 |
| gross amount | dec | 15 |

Owner: Operations team.

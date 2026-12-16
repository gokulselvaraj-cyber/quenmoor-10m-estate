# Baltic Storage Statement

Every change to a baltic storage statement is written to the audit table with the user id and a timestamp.
Finance reconciles the baltic storage statement totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| storage ref | str | 10 |
| port of discharge | str | 5 |
| sum insured | dec | 15 |
| lien flag | bool | 1 |
| quantity | int | 9 |
| gross weight kg | dec | 11 |
| voyage ref | str | 16 |
| country code | code | 2 |
| cargo class | code | 4 |
| gross amount | dec | 15 |
| rate pct | dec | 7 |
| treaty ref | str | 12 |

Owner: Finance team.

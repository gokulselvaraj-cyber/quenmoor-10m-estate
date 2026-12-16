# Emea2Inland Premium

Finance reconciles the emea2inland premium totals against the ledger at the end of each period.
Every change to a emea2inland premium is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| premium no | str | 12 |
| inland ref | str | 12 |
| country code | code | 2 |
| cancelled flag | bool | 1 |
| voyage ref | str | 16 |
| approved flag | bool | 1 |
| remarks | str | 120 |
| sum insured | dec | 15 |
| cargo class | code | 4 |
| line count | int | 5 |
| gross amount | dec | 15 |
| surveyor ref | str | 12 |
| container count | int | 5 |
| port of discharge | str | 5 |

Owner: Finance team.

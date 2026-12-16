# Baltic1Transit Document

Finance reconciles the baltic1transit document totals against the ledger at the end of each period.
Every change to a baltic1transit document is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| transit ref | str | 10 |
| cancelled flag | bool | 1 |
| line count | int | 5 |
| remarks | str | 120 |
| peril code | code | 4 |
| quantity | int | 9 |
| surveyor ref | str | 12 |
| port of loading | str | 5 |
| sum insured | dec | 15 |

Owner: Operations team.

# Baltic1Offshore Slip

Finance reconciles the baltic1offshore slip totals against the ledger at the end of each period.
Every change to a baltic1offshore slip is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| offshore ref | str | 16 |
| sum insured | dec | 15 |
| gross amount | dec | 15 |
| effective date | date | 8 |
| voyage ref | str | 16 |
| gross weight kg | dec | 11 |
| treaty ref | str | 12 |
| net amount | dec | 15 |

Owner: Finance team.

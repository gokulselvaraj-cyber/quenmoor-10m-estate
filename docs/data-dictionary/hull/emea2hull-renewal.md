# Emea2Hull Renewal

Every change to a emea2hull renewal is written to the audit table with the user id and a timestamp.
Finance reconciles the emea2hull renewal totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| renewal no | str | 12 |
| hull ref | str | 16 |
| deductible amount | dec | 15 |
| reserve amount | dec | 15 |
| created by | str | 12 |
| line count | int | 5 |
| status code | code | 3 |
| updated ts | ts | 26 |
| gross weight kg | dec | 11 |
| treaty ref | str | 12 |
| remarks | str | 120 |
| peril code | code | 4 |
| cargo class | code | 4 |
| net amount | dec | 15 |

Owner: Underwriting team.

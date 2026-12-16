# Levant2Hull Document

Finance reconciles the levant2hull document totals against the ledger at the end of each period.
Every change to a levant2hull document is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| hull ref | str | 10 |
| vessel name | str | 40 |
| gross weight kg | dec | 11 |
| cargo class | code | 4 |
| port of discharge | str | 5 |
| line count | int | 5 |
| sum insured | dec | 15 |
| reserve amount | dec | 15 |

Owner: Underwriting team.

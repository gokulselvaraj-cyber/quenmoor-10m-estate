# Levant Project Statement

Finance reconciles the levant project statement totals against the ledger at the end of each period.
Every change to a levant project statement is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| project ref | str | 12 |
| effective date | date | 8 |
| net amount | dec | 15 |
| currency code | code | 3 |
| country code | code | 2 |
| treaty ref | str | 12 |
| surveyor ref | str | 12 |
| vessel name | str | 40 |
| tax amount | dec | 13 |

Owner: Claims team.

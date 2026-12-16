# Levant2Inland Cession

Finance reconciles the levant2inland cession totals against the ledger at the end of each period.
Every change to a levant2inland cession is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| inland ref | str | 12 |
| rate pct | dec | 7 |
| cancelled flag | bool | 1 |
| net amount | dec | 15 |
| treaty ref | str | 12 |
| created by | str | 12 |
| insured name | str | 60 |
| quantity | int | 9 |
| vessel name | str | 40 |
| priority | int | 3 |

Owner: Underwriting team.

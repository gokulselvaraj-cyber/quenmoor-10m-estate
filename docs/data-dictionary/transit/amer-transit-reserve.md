# Amer Transit Reserve

Finance reconciles the amer transit reserve totals against the ledger at the end of each period.
Every change to a amer transit reserve is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| transit ref | str | 10 |
| quantity | int | 9 |
| cancelled flag | bool | 1 |
| treaty ref | str | 12 |
| net amount | dec | 15 |
| created by | str | 12 |
| updated ts | ts | 26 |
| gross amount | dec | 15 |
| reserve amount | dec | 15 |
| cargo class | code | 4 |

Owner: Claims team.

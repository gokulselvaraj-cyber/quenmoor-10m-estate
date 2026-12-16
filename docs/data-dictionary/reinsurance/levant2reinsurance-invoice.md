# Levant2Reinsurance Invoice

Every change to a levant2reinsurance invoice is written to the audit table with the user id and a timestamp.
Finance reconciles the levant2reinsurance invoice totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| reinsurance ref | str | 16 |
| priority | int | 3 |
| expiry date | date | 8 |
| quantity | int | 9 |
| surveyor ref | str | 12 |
| created by | str | 12 |
| broker ref | str | 14 |
| cargo class | code | 4 |
| updated ts | ts | 26 |
| gross weight kg | dec | 11 |
| cancelled flag | bool | 1 |

Owner: Claims team.

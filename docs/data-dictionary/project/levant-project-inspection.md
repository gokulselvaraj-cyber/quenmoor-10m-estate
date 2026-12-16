# Levant Project Inspection

Every change to a levant project inspection is written to the audit table with the user id and a timestamp.
Finance reconciles the levant project inspection totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| project ref | str | 12 |
| gross amount | dec | 15 |
| deductible amount | dec | 15 |
| expiry date | date | 8 |
| surveyor ref | str | 12 |
| broker ref | str | 14 |
| created by | str | 12 |
| created ts | ts | 26 |

Owner: Reinsurance team.

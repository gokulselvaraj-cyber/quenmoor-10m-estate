# Amer Transit Vessel

Every change to a amer transit vessel is written to the audit table with the user id and a timestamp.
Finance reconciles the amer transit vessel totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| vessel no | str | 12 |
| transit ref | str | 10 |
| voyage ref | str | 16 |
| deductible amount | dec | 15 |
| created ts | ts | 26 |
| priority | int | 3 |
| cancelled flag | bool | 1 |
| vessel name | str | 40 |
| surveyor ref | str | 12 |
| treaty ref | str | 12 |

Owner: Reinsurance team.

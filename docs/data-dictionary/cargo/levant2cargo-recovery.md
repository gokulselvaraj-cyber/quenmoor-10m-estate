# Levant2Cargo Recovery

Finance reconciles the levant2cargo recovery totals against the ledger at the end of each period.
Every change to a levant2cargo recovery is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| cargo ref | str | 16 |
| country code | code | 2 |
| updated ts | ts | 26 |
| expiry date | date | 8 |
| contact email | str | 80 |
| net amount | dec | 15 |
| vessel name | str | 40 |
| gross amount | dec | 15 |

Owner: Reinsurance team.

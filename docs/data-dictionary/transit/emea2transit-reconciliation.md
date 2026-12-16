# Emea2Transit Reconciliation

The emea2transit reconciliation is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the emea2transit reconciliation totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| transit ref | str | 10 |
| vessel name | str | 40 |
| cargo class | code | 4 |
| currency code | code | 3 |
| country code | code | 2 |
| surveyor ref | str | 12 |
| gross weight kg | dec | 11 |
| port of discharge | str | 5 |
| updated ts | ts | 26 |
| broker ref | str | 14 |
| tax amount | dec | 13 |
| effective date | date | 8 |
| net amount | dec | 15 |

Owner: Reinsurance team.

# Iberia1Project Settlement

Finance reconciles the iberia1project settlement totals against the ledger at the end of each period.
Every change to a iberia1project settlement is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| project ref | str | 12 |
| lien flag | bool | 1 |
| cancelled flag | bool | 1 |
| expiry date | date | 8 |
| settlement date | date | 8 |
| surveyor ref | str | 12 |
| created by | str | 12 |
| cargo class | code | 4 |
| vessel name | str | 40 |
| peril code | code | 4 |
| insured name | str | 60 |
| quantity | int | 9 |

Owner: Reinsurance team.

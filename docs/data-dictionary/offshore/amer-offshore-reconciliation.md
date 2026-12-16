# Amer Offshore Reconciliation

The amer offshore reconciliation is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the amer offshore reconciliation totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| offshore ref | str | 16 |
| effective date | date | 8 |
| settlement date | date | 8 |
| insured name | str | 60 |
| created by | str | 12 |
| expiry date | date | 8 |
| gross amount | dec | 15 |
| port of discharge | str | 5 |
| sum insured | dec | 15 |

Owner: Underwriting team.

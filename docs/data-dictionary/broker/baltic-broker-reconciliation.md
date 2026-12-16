# Baltic Broker Reconciliation

Underwriting authority limits apply to the baltic broker reconciliation; amounts above the limit go to a referral queue.
Finance reconciles the baltic broker reconciliation totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| broker ref | str | 12 |
| surveyor ref | str | 12 |
| contact email | str | 80 |
| status code | code | 3 |
| remarks | str | 120 |
| updated ts | ts | 26 |
| port of discharge | str | 5 |
| quantity | int | 9 |
| net amount | dec | 15 |
| gross weight kg | dec | 11 |

Owner: Reinsurance team.

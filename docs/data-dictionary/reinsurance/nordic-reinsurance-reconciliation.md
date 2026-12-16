# Nordic Reinsurance Reconciliation

The nordic reinsurance reconciliation is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the nordic reinsurance reconciliation; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| reinsurance ref | str | 10 |
| effective date | date | 8 |
| contact email | str | 80 |
| peril code | code | 4 |
| created by | str | 12 |
| currency code | code | 3 |
| gross amount | dec | 15 |
| port of loading | str | 5 |
| cargo class | code | 4 |
| vessel name | str | 40 |
| cancelled flag | bool | 1 |
| quantity | int | 9 |

Owner: Reinsurance team.

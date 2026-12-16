# Amer1Storage Reconciliation

The amer1storage reconciliation is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the amer1storage reconciliation; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| storage ref | str | 16 |
| peril code | code | 4 |
| settlement date | date | 8 |
| port of discharge | str | 5 |
| approved flag | bool | 1 |
| broker ref | str | 14 |
| quantity | int | 9 |
| effective date | date | 8 |

Owner: Finance team.

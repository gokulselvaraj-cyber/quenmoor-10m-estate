# Amer Broker Reconciliation

The amer broker reconciliation is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the amer broker reconciliation; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| broker ref | str | 16 |
| container count | int | 5 |
| country code | code | 2 |
| effective date | date | 8 |
| quantity | int | 9 |
| priority | int | 3 |
| line count | int | 5 |
| reserve amount | dec | 15 |

Owner: Reinsurance team.

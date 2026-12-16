# Emea Reinsurance Reconciliation

The emea reinsurance reconciliation is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the emea reinsurance reconciliation; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| reinsurance ref | str | 16 |
| effective date | date | 8 |
| country code | code | 2 |
| net amount | dec | 15 |
| peril code | code | 4 |
| currency code | code | 3 |
| status code | code | 3 |
| remarks | str | 120 |
| tax amount | dec | 13 |
| vessel name | str | 40 |
| surveyor ref | str | 12 |
| lien flag | bool | 1 |

Owner: Reinsurance team.

# Amer Project Retrocession

The amer project retrocession is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the amer project retrocession; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| retrocession no | str | 12 |
| project ref | str | 16 |
| expiry date | date | 8 |
| country code | code | 2 |
| container count | int | 5 |
| deductible amount | dec | 15 |
| lien flag | bool | 1 |
| vessel name | str | 40 |
| voyage ref | str | 16 |
| created by | str | 12 |
| broker ref | str | 14 |

Owner: Reinsurance team.

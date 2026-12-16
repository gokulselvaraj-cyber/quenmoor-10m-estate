# Apac1Storage Retrocession

The nightly batch picks up open apac1storage retrocession records and carries them into the bordereau extract.
Underwriting authority limits apply to the apac1storage retrocession; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| retrocession no | str | 12 |
| storage ref | str | 16 |
| currency code | code | 3 |
| port of discharge | str | 5 |
| quantity | int | 9 |
| expiry date | date | 8 |
| gross weight kg | dec | 11 |
| line count | int | 5 |
| gross amount | dec | 15 |
| effective date | date | 8 |
| container count | int | 5 |

Owner: Underwriting team.

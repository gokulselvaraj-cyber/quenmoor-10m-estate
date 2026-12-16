# Apac Storage Retrocession

The nightly batch picks up open apac storage retrocession records and carries them into the bordereau extract.
Underwriting authority limits apply to the apac storage retrocession; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| retrocession no | str | 12 |
| storage ref | str | 10 |
| remarks | str | 120 |
| port of loading | str | 5 |
| reserve amount | dec | 15 |
| sum insured | dec | 15 |
| expiry date | date | 8 |
| gross weight kg | dec | 11 |
| vessel name | str | 40 |
| line count | int | 5 |
| port of discharge | str | 5 |
| currency code | code | 3 |
| cancelled flag | bool | 1 |
| gross amount | dec | 15 |

Owner: Underwriting team.

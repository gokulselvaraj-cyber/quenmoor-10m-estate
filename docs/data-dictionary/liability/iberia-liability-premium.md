# Iberia Liability Premium

The iberia liability premium is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the iberia liability premium; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| premium no | str | 12 |
| liability ref | str | 16 |
| effective date | date | 8 |
| priority | int | 3 |
| approved flag | bool | 1 |
| rate pct | dec | 7 |
| lien flag | bool | 1 |
| insured name | str | 60 |
| currency code | code | 3 |
| sum insured | dec | 15 |
| settlement date | date | 8 |

Owner: Claims team.

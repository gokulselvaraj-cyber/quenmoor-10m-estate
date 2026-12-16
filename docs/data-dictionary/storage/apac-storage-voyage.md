# Apac Storage Voyage

Underwriting authority limits apply to the apac storage voyage; amounts above the limit go to a referral queue.
The apac storage voyage is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| voyage no | str | 12 |
| storage ref | str | 12 |
| broker ref | str | 14 |
| currency code | code | 3 |
| line count | int | 5 |
| contact email | str | 80 |
| effective date | date | 8 |
| vessel name | str | 40 |
| reserve amount | dec | 15 |

Owner: Reinsurance team.

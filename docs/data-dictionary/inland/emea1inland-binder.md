# Emea1Inland Binder

Underwriting authority limits apply to the emea1inland binder; amounts above the limit go to a referral queue.
The emea1inland binder is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| binder no | str | 12 |
| inland ref | str | 16 |
| rate pct | dec | 7 |
| effective date | date | 8 |
| vessel name | str | 40 |
| currency code | code | 3 |
| status code | code | 3 |
| gross weight kg | dec | 11 |
| quantity | int | 9 |
| contact email | str | 80 |

Owner: Reinsurance team.

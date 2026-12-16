# Emea Transit Renewal

Underwriting authority limits apply to the emea transit renewal; amounts above the limit go to a referral queue.
The emea transit renewal is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| renewal no | str | 12 |
| transit ref | str | 12 |
| voyage ref | str | 16 |
| treaty ref | str | 12 |
| container count | int | 5 |
| updated ts | ts | 26 |
| effective date | date | 8 |
| deductible amount | dec | 15 |
| created by | str | 12 |
| expiry date | date | 8 |
| status code | code | 3 |
| quantity | int | 9 |

Owner: Reinsurance team.

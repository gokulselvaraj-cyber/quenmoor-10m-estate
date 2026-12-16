# Emea1Fleet Inspection

Underwriting authority limits apply to the emea1fleet inspection; amounts above the limit go to a referral queue.
The emea1fleet inspection is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| fleet ref | str | 10 |
| currency code | code | 3 |
| quantity | int | 9 |
| lien flag | bool | 1 |
| status code | code | 3 |
| settlement date | date | 8 |
| insured name | str | 60 |
| sum insured | dec | 15 |
| country code | code | 2 |
| expiry date | date | 8 |
| treaty ref | str | 12 |

Owner: Reinsurance team.

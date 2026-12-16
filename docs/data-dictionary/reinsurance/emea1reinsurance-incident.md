# Emea1Reinsurance Incident

Underwriting authority limits apply to the emea1reinsurance incident; amounts above the limit go to a referral queue.
The emea1reinsurance incident is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| reinsurance ref | str | 16 |
| insured name | str | 60 |
| rate pct | dec | 7 |
| line count | int | 5 |
| cancelled flag | bool | 1 |
| lien flag | bool | 1 |
| treaty ref | str | 12 |
| net amount | dec | 15 |
| contact email | str | 80 |
| deductible amount | dec | 15 |
| currency code | code | 3 |
| updated ts | ts | 26 |
| effective date | date | 8 |

Owner: Operations team.

# Emea Cargo Reserve

Underwriting authority limits apply to the emea cargo reserve; amounts above the limit go to a referral queue.
The nightly batch picks up open emea cargo reserve records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| cargo ref | str | 10 |
| deductible amount | dec | 15 |
| broker ref | str | 14 |
| tax amount | dec | 13 |
| currency code | code | 3 |
| vessel name | str | 40 |
| rate pct | dec | 7 |
| effective date | date | 8 |
| port of loading | str | 5 |

Owner: Reinsurance team.

# Emea Cargo Exposure

Underwriting authority limits apply to the emea cargo exposure; amounts above the limit go to a referral queue.
The nightly batch picks up open emea cargo exposure records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| cargo ref | str | 16 |
| port of loading | str | 5 |
| updated ts | ts | 26 |
| currency code | code | 3 |
| expiry date | date | 8 |
| settlement date | date | 8 |
| broker ref | str | 14 |
| quantity | int | 9 |
| net amount | dec | 15 |
| status code | code | 3 |

Owner: Reinsurance team.

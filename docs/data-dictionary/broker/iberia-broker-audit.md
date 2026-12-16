# Iberia Broker Audit

Underwriting authority limits apply to the iberia broker audit; amounts above the limit go to a referral queue.
The nightly batch picks up open iberia broker audit records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| broker ref | str | 12 |
| reserve amount | dec | 15 |
| remarks | str | 120 |
| sum insured | dec | 15 |
| updated ts | ts | 26 |
| rate pct | dec | 7 |
| quantity | int | 9 |
| expiry date | date | 8 |
| port of discharge | str | 5 |
| currency code | code | 3 |
| priority | int | 3 |
| container count | int | 5 |
| net amount | dec | 15 |

Owner: Operations team.

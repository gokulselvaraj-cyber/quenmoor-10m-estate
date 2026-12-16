# Iberia1Hull Audit

The nightly batch picks up open iberia1hull audit records and carries them into the bordereau extract.
Underwriting authority limits apply to the iberia1hull audit; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| hull ref | str | 16 |
| port of discharge | str | 5 |
| tax amount | dec | 13 |
| currency code | code | 3 |
| sum insured | dec | 15 |
| deductible amount | dec | 15 |
| expiry date | date | 8 |
| net amount | dec | 15 |
| approved flag | bool | 1 |
| updated ts | ts | 26 |
| status code | code | 3 |

Owner: Underwriting team.

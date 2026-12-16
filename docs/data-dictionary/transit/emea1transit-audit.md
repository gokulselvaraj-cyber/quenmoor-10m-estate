# Emea1Transit Audit

Underwriting authority limits apply to the emea1transit audit; amounts above the limit go to a referral queue.
The nightly batch picks up open emea1transit audit records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| transit ref | str | 16 |
| effective date | date | 8 |
| approved flag | bool | 1 |
| tax amount | dec | 13 |
| updated ts | ts | 26 |
| created ts | ts | 26 |
| vessel name | str | 40 |
| deductible amount | dec | 15 |
| port of discharge | str | 5 |
| port of loading | str | 5 |
| status code | code | 3 |

Owner: Operations team.

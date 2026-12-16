# Iberia Offshore Audit

Underwriting authority limits apply to the iberia offshore audit; amounts above the limit go to a referral queue.
The nightly batch picks up open iberia offshore audit records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| offshore ref | str | 16 |
| remarks | str | 120 |
| insured name | str | 60 |
| cancelled flag | bool | 1 |
| vessel name | str | 40 |
| deductible amount | dec | 15 |
| effective date | date | 8 |
| port of loading | str | 5 |
| treaty ref | str | 12 |

Owner: Operations team.

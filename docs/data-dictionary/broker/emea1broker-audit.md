# Emea1Broker Audit

Underwriting authority limits apply to the emea1broker audit; amounts above the limit go to a referral queue.
Every change to a emea1broker audit is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| broker ref | str | 12 |
| gross amount | dec | 15 |
| updated ts | ts | 26 |
| settlement date | date | 8 |
| expiry date | date | 8 |
| voyage ref | str | 16 |
| treaty ref | str | 12 |
| created by | str | 12 |
| net amount | dec | 15 |
| sum insured | dec | 15 |
| deductible amount | dec | 15 |
| port of loading | str | 5 |
| insured name | str | 60 |

Owner: Reinsurance team.

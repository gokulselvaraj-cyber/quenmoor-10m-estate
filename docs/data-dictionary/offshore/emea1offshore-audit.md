# Emea1Offshore Audit

Underwriting authority limits apply to the emea1offshore audit; amounts above the limit go to a referral queue.
Every change to a emea1offshore audit is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| offshore ref | str | 10 |
| settlement date | date | 8 |
| updated ts | ts | 26 |
| currency code | code | 3 |
| country code | code | 2 |
| quantity | int | 9 |
| port of loading | str | 5 |
| priority | int | 3 |
| voyage ref | str | 16 |
| sum insured | dec | 15 |
| treaty ref | str | 12 |
| deductible amount | dec | 15 |

Owner: Reinsurance team.

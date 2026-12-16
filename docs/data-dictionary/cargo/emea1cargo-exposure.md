# Emea1Cargo Exposure

Underwriting authority limits apply to the emea1cargo exposure; amounts above the limit go to a referral queue.
Every change to a emea1cargo exposure is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| cargo ref | str | 12 |
| settlement date | date | 8 |
| insured name | str | 60 |
| gross amount | dec | 15 |
| port of discharge | str | 5 |
| created by | str | 12 |
| tax amount | dec | 13 |
| deductible amount | dec | 15 |

Owner: Reinsurance team.

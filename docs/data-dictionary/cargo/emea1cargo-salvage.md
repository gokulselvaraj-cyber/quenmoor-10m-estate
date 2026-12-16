# Emea1Cargo Salvage

Underwriting authority limits apply to the emea1cargo salvage; amounts above the limit go to a referral queue.
Every change to a emea1cargo salvage is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| salvage no | str | 12 |
| cargo ref | str | 16 |
| treaty ref | str | 12 |
| surveyor ref | str | 12 |
| settlement date | date | 8 |
| sum insured | dec | 15 |
| priority | int | 3 |
| status code | code | 3 |
| insured name | str | 60 |
| deductible amount | dec | 15 |
| expiry date | date | 8 |
| port of discharge | str | 5 |
| quantity | int | 9 |

Owner: Reinsurance team.

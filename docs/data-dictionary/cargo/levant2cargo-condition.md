# Levant2Cargo Condition

Underwriting authority limits apply to the levant2cargo condition; amounts above the limit go to a referral queue.
The nightly batch picks up open levant2cargo condition records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| cargo ref | str | 12 |
| created by | str | 12 |
| cargo class | code | 4 |
| broker ref | str | 14 |
| priority | int | 3 |
| port of loading | str | 5 |
| settlement date | date | 8 |
| currency code | code | 3 |
| sum insured | dec | 15 |

Owner: Reinsurance team.

# Emea2Reinsurance Container

Every change to a emea2reinsurance container is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the emea2reinsurance container; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| reinsurance ref | str | 10 |
| deductible amount | dec | 15 |
| cancelled flag | bool | 1 |
| tax amount | dec | 13 |
| net amount | dec | 15 |
| currency code | code | 3 |
| settlement date | date | 8 |
| sum insured | dec | 15 |
| created ts | ts | 26 |
| cargo class | code | 4 |
| port of loading | str | 5 |
| country code | code | 2 |

Owner: Underwriting team.

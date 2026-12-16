# Emea Broker Payment

Every change to a emea broker payment is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the emea broker payment; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| broker ref | str | 10 |
| status code | code | 3 |
| cancelled flag | bool | 1 |
| deductible amount | dec | 15 |
| priority | int | 3 |
| treaty ref | str | 12 |
| currency code | code | 3 |
| line count | int | 5 |
| effective date | date | 8 |
| gross amount | dec | 15 |
| created by | str | 12 |

Owner: Claims team.

# Apac Broker Inspection

Underwriting authority limits apply to the apac broker inspection; amounts above the limit go to a referral queue.
Every change to a apac broker inspection is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| broker ref | str | 12 |
| cancelled flag | bool | 1 |
| created ts | ts | 26 |
| status code | code | 3 |
| priority | int | 3 |
| remarks | str | 120 |
| deductible amount | dec | 15 |
| cargo class | code | 4 |
| insured name | str | 60 |
| approved flag | bool | 1 |
| reserve amount | dec | 15 |
| currency code | code | 3 |
| voyage ref | str | 16 |

Owner: Underwriting team.

# Levant2Project Cancellation

Underwriting authority limits apply to the levant2project cancellation; amounts above the limit go to a referral queue.
Every change to a levant2project cancellation is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| cancellation no | str | 12 |
| project ref | str | 12 |
| gross amount | dec | 15 |
| priority | int | 3 |
| cargo class | code | 4 |
| deductible amount | dec | 15 |
| port of discharge | str | 5 |
| broker ref | str | 14 |
| port of loading | str | 5 |
| remarks | str | 120 |
| currency code | code | 3 |
| reserve amount | dec | 15 |
| expiry date | date | 8 |

Owner: Claims team.

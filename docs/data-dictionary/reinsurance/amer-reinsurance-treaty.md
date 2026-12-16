# Amer Reinsurance Treaty

Underwriting authority limits apply to the amer reinsurance treaty; amounts above the limit go to a referral queue.
The amer reinsurance treaty is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| treaty no | str | 12 |
| reinsurance ref | str | 10 |
| line count | int | 5 |
| remarks | str | 120 |
| insured name | str | 60 |
| effective date | date | 8 |
| cargo class | code | 4 |
| status code | code | 3 |
| port of discharge | str | 5 |
| currency code | code | 3 |
| port of loading | str | 5 |

Owner: Claims team.

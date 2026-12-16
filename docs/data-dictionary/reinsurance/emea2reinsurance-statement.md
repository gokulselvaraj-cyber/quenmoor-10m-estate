# Emea2Reinsurance Statement

Every change to a emea2reinsurance statement is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the emea2reinsurance statement; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| reinsurance ref | str | 12 |
| peril code | code | 4 |
| expiry date | date | 8 |
| container count | int | 5 |
| insured name | str | 60 |
| created ts | ts | 26 |
| line count | int | 5 |
| effective date | date | 8 |
| cargo class | code | 4 |
| port of loading | str | 5 |
| port of discharge | str | 5 |

Owner: Underwriting team.

# Iberia1Project Reserve

Every change to a iberia1project reserve is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the iberia1project reserve; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| project ref | str | 16 |
| vessel name | str | 40 |
| created ts | ts | 26 |
| peril code | code | 4 |
| line count | int | 5 |
| container count | int | 5 |
| broker ref | str | 14 |
| insured name | str | 60 |

Owner: Claims team.

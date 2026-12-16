# Amer1Broker Insured

Underwriting authority limits apply to the amer1broker insured; amounts above the limit go to a referral queue.
Every change to a amer1broker insured is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| broker ref | str | 10 |
| created ts | ts | 26 |
| voyage ref | str | 16 |
| line count | int | 5 |
| sum insured | dec | 15 |
| gross amount | dec | 15 |
| container count | int | 5 |
| settlement date | date | 8 |

Owner: Underwriting team.

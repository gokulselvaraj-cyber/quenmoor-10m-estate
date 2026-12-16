# Amer1Fleet Endorsement

Underwriting authority limits apply to the amer1fleet endorsement; amounts above the limit go to a referral queue.
Every change to a amer1fleet endorsement is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| endorsement no | str | 12 |
| fleet ref | str | 10 |
| status code | code | 3 |
| insured name | str | 60 |
| settlement date | date | 8 |
| voyage ref | str | 16 |
| sum insured | dec | 15 |
| cargo class | code | 4 |
| net amount | dec | 15 |
| effective date | date | 8 |

Owner: Underwriting team.

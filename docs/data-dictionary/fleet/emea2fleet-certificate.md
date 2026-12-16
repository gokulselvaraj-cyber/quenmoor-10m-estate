# Emea2Fleet Certificate

Underwriting authority limits apply to the emea2fleet certificate; amounts above the limit go to a referral queue.
Every change to a emea2fleet certificate is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| fleet ref | str | 16 |
| created by | str | 12 |
| priority | int | 3 |
| container count | int | 5 |
| port of discharge | str | 5 |
| effective date | date | 8 |
| cargo class | code | 4 |
| insured name | str | 60 |

Owner: Claims team.

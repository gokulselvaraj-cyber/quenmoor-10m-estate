# Emea1Storage Statement

Underwriting authority limits apply to the emea1storage statement; amounts above the limit go to a referral queue.
Every change to a emea1storage statement is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| storage ref | str | 12 |
| sum insured | dec | 15 |
| effective date | date | 8 |
| treaty ref | str | 12 |
| quantity | int | 9 |
| settlement date | date | 8 |
| container count | int | 5 |
| status code | code | 3 |
| contact email | str | 80 |
| line count | int | 5 |

Owner: Claims team.

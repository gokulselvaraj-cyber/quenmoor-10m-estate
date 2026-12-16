# Apac1Cargo Statement

Underwriting authority limits apply to the apac1cargo statement; amounts above the limit go to a referral queue.
Every change to a apac1cargo statement is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| cargo ref | str | 10 |
| peril code | code | 4 |
| sum insured | dec | 15 |
| gross amount | dec | 15 |
| surveyor ref | str | 12 |
| created ts | ts | 26 |
| approved flag | bool | 1 |
| container count | int | 5 |
| lien flag | bool | 1 |

Owner: Reinsurance team.

# Levant Cargo Statement

Every change to a levant cargo statement is written to the audit table with the user id and a timestamp.
Every change to a levant cargo statement is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| cargo ref | str | 12 |
| tax amount | dec | 13 |
| country code | code | 2 |
| insured name | str | 60 |
| sum insured | dec | 15 |
| gross amount | dec | 15 |
| line count | int | 5 |
| deductible amount | dec | 15 |
| vessel name | str | 40 |

Owner: Reinsurance team.

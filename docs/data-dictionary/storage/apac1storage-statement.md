# Apac1Storage Statement

Finance reconciles the apac1storage statement totals against the ledger at the end of each period.
Every change to a apac1storage statement is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| storage ref | str | 12 |
| expiry date | date | 8 |
| status code | code | 3 |
| insured name | str | 60 |
| country code | code | 2 |
| surveyor ref | str | 12 |
| created by | str | 12 |
| effective date | date | 8 |
| priority | int | 3 |
| currency code | code | 3 |
| net amount | dec | 15 |
| broker ref | str | 14 |

Owner: Operations team.

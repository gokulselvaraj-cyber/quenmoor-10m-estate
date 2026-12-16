# Hull Renewal

Underwriting authority limits apply to the hull renewal; amounts above the limit go to a referral queue.
Every change to a hull renewal is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| renewal no | str | 12 |
| hull ref | str | 12 |
| net amount | dec | 15 |
| priority | int | 3 |
| insured name | str | 60 |
| sum insured | dec | 15 |
| settlement date | date | 8 |
| port of discharge | str | 5 |
| cargo class | code | 4 |
| gross amount | dec | 15 |

Owner: Underwriting team.

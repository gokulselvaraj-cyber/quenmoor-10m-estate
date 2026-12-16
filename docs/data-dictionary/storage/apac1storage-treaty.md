# Apac1Storage Treaty

Underwriting authority limits apply to the apac1storage treaty; amounts above the limit go to a referral queue.
Every change to a apac1storage treaty is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| treaty no | str | 12 |
| storage ref | str | 16 |
| port of discharge | str | 5 |
| currency code | code | 3 |
| remarks | str | 120 |
| insured name | str | 60 |
| settlement date | date | 8 |
| country code | code | 2 |
| cargo class | code | 4 |
| deductible amount | dec | 15 |
| updated ts | ts | 26 |

Owner: Underwriting team.

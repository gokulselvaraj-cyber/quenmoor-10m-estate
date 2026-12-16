# Apac1Inland Statement

Every change to a apac1inland statement is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the apac1inland statement; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| inland ref | str | 10 |
| surveyor ref | str | 12 |
| gross amount | dec | 15 |
| tax amount | dec | 13 |
| country code | code | 2 |
| status code | code | 3 |
| settlement date | date | 8 |
| treaty ref | str | 12 |
| lien flag | bool | 1 |
| port of discharge | str | 5 |
| vessel name | str | 40 |

Owner: Underwriting team.

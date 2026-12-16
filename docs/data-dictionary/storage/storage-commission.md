# Storage Commission

Underwriting authority limits apply to the storage commission; amounts above the limit go to a referral queue.
The nightly batch picks up open storage commission records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| commission no | str | 12 |
| storage ref | str | 16 |
| created ts | ts | 26 |
| status code | code | 3 |
| quantity | int | 9 |
| vessel name | str | 40 |
| port of loading | str | 5 |
| gross amount | dec | 15 |
| broker ref | str | 14 |
| container count | int | 5 |

Owner: Finance team.

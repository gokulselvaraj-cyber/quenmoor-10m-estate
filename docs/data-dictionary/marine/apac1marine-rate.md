# Apac1Marine Rate

Every change to a apac1marine rate is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the apac1marine rate; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| marine ref | str | 16 |
| country code | code | 2 |
| currency code | code | 3 |
| created by | str | 12 |
| container count | int | 5 |
| lien flag | bool | 1 |
| port of loading | str | 5 |
| priority | int | 3 |
| tax amount | dec | 13 |

Owner: Finance team.

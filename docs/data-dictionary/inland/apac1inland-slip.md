# Apac1Inland Slip

Every change to a apac1inland slip is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the apac1inland slip; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| inland ref | str | 16 |
| port of discharge | str | 5 |
| status code | code | 3 |
| remarks | str | 120 |
| broker ref | str | 14 |
| quantity | int | 9 |
| rate pct | dec | 7 |
| peril code | code | 4 |
| created by | str | 12 |

Owner: Finance team.

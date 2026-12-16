# Iberia1Offshore Referral

Every change to a iberia1offshore referral is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the iberia1offshore referral; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| offshore ref | str | 12 |
| approved flag | bool | 1 |
| currency code | code | 3 |
| sum insured | dec | 15 |
| contact email | str | 80 |
| gross amount | dec | 15 |
| remarks | str | 120 |
| port of discharge | str | 5 |
| status code | code | 3 |
| created by | str | 12 |
| cargo class | code | 4 |
| net amount | dec | 15 |
| quantity | int | 9 |

Owner: Claims team.

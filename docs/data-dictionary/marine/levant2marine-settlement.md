# Levant2Marine Settlement

Underwriting authority limits apply to the levant2marine settlement; amounts above the limit go to a referral queue.
Every change to a levant2marine settlement is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| marine ref | str | 16 |
| rate pct | dec | 7 |
| settlement date | date | 8 |
| contact email | str | 80 |
| approved flag | bool | 1 |
| cargo class | code | 4 |
| gross amount | dec | 15 |
| status code | code | 3 |
| surveyor ref | str | 12 |

Owner: Finance team.

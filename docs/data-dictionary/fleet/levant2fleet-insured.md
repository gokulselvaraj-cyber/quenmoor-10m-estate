# Levant2Fleet Insured

Underwriting authority limits apply to the levant2fleet insured; amounts above the limit go to a referral queue.
Every change to a levant2fleet insured is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| fleet ref | str | 16 |
| settlement date | date | 8 |
| cancelled flag | bool | 1 |
| quantity | int | 9 |
| remarks | str | 120 |
| created by | str | 12 |
| updated ts | ts | 26 |
| net amount | dec | 15 |
| status code | code | 3 |
| line count | int | 5 |
| container count | int | 5 |

Owner: Finance team.

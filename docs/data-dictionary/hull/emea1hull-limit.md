# Emea1Hull Limit

Underwriting authority limits apply to the emea1hull limit; amounts above the limit go to a referral queue.
Every change to a emea1hull limit is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| hull ref | str | 16 |
| created by | str | 12 |
| rate pct | dec | 7 |
| quantity | int | 9 |
| peril code | code | 4 |
| contact email | str | 80 |
| deductible amount | dec | 15 |
| reserve amount | dec | 15 |

Owner: Finance team.

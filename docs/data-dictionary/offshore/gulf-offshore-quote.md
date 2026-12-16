# Gulf Offshore Quote

Underwriting authority limits apply to the gulf offshore quote; amounts above the limit go to a referral queue.
Every change to a gulf offshore quote is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| quote no | str | 12 |
| offshore ref | str | 16 |
| net amount | dec | 15 |
| updated ts | ts | 26 |
| remarks | str | 120 |
| container count | int | 5 |
| rate pct | dec | 7 |
| insured name | str | 60 |
| broker ref | str | 14 |
| line count | int | 5 |
| lien flag | bool | 1 |
| created by | str | 12 |
| deductible amount | dec | 15 |

Owner: Finance team.

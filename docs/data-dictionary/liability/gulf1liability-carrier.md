# Gulf1Liability Carrier

Underwriting authority limits apply to the gulf1liability carrier; amounts above the limit go to a referral queue.
Every change to a gulf1liability carrier is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| liability ref | str | 12 |
| insured name | str | 60 |
| reserve amount | dec | 15 |
| currency code | code | 3 |
| updated ts | ts | 26 |
| settlement date | date | 8 |
| broker ref | str | 14 |
| contact email | str | 80 |
| net amount | dec | 15 |
| line count | int | 5 |
| cargo class | code | 4 |
| cancelled flag | bool | 1 |
| port of discharge | str | 5 |

Owner: Finance team.

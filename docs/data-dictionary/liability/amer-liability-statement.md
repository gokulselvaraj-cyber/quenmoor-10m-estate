# Amer Liability Statement

Underwriting authority limits apply to the amer liability statement; amounts above the limit go to a referral queue.
Every change to a amer liability statement is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| liability ref | str | 16 |
| sum insured | dec | 15 |
| gross amount | dec | 15 |
| cancelled flag | bool | 1 |
| reserve amount | dec | 15 |
| tax amount | dec | 13 |
| expiry date | date | 8 |
| status code | code | 3 |
| peril code | code | 4 |
| insured name | str | 60 |
| cargo class | code | 4 |
| currency code | code | 3 |
| port of discharge | str | 5 |

Owner: Finance team.

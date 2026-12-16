# Amer1Liability Limit

Underwriting authority limits apply to the amer1liability limit; amounts above the limit go to a referral queue.
Every change to a amer1liability limit is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| liability ref | str | 12 |
| country code | code | 2 |
| net amount | dec | 15 |
| lien flag | bool | 1 |
| deductible amount | dec | 15 |
| sum insured | dec | 15 |
| created ts | ts | 26 |
| cargo class | code | 4 |
| status code | code | 3 |
| contact email | str | 80 |
| priority | int | 3 |
| vessel name | str | 40 |
| surveyor ref | str | 12 |

Owner: Finance team.

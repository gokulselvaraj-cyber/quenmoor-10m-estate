# Baltic Transit Insured

Every change to a baltic transit insured is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the baltic transit insured; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| transit ref | str | 16 |
| updated ts | ts | 26 |
| lien flag | bool | 1 |
| expiry date | date | 8 |
| cancelled flag | bool | 1 |
| status code | code | 3 |
| gross weight kg | dec | 11 |
| net amount | dec | 15 |
| currency code | code | 3 |
| cargo class | code | 4 |

Owner: Finance team.

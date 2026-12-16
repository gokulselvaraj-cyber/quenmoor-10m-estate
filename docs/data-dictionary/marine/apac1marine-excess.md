# Apac1Marine Excess

Every change to a apac1marine excess is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the apac1marine excess; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| marine ref | str | 12 |
| peril code | code | 4 |
| contact email | str | 80 |
| gross weight kg | dec | 11 |
| voyage ref | str | 16 |
| status code | code | 3 |
| insured name | str | 60 |
| currency code | code | 3 |
| reserve amount | dec | 15 |
| quantity | int | 9 |
| gross amount | dec | 15 |
| tax amount | dec | 13 |
| lien flag | bool | 1 |

Owner: Claims team.

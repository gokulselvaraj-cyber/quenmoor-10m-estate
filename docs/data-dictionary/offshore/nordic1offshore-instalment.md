# Nordic1Offshore Instalment

Every change to a nordic1offshore instalment is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the nordic1offshore instalment; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| offshore ref | str | 16 |
| contact email | str | 80 |
| cargo class | code | 4 |
| peril code | code | 4 |
| line count | int | 5 |
| vessel name | str | 40 |
| deductible amount | dec | 15 |
| updated ts | ts | 26 |
| quantity | int | 9 |

Owner: Reinsurance team.

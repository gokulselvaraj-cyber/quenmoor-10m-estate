# Nordic1Inland Renewal

Underwriting authority limits apply to the nordic1inland renewal; amounts above the limit go to a referral queue.
The nightly batch picks up open nordic1inland renewal records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| renewal no | str | 12 |
| inland ref | str | 12 |
| created ts | ts | 26 |
| quantity | int | 9 |
| reserve amount | dec | 15 |
| peril code | code | 4 |
| gross weight kg | dec | 11 |
| insured name | str | 60 |
| tax amount | dec | 13 |

Owner: Operations team.

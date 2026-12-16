# Nordic1Inland Inspection

Every change to a nordic1inland inspection is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the nordic1inland inspection; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| inland ref | str | 16 |
| voyage ref | str | 16 |
| insured name | str | 60 |
| surveyor ref | str | 12 |
| tax amount | dec | 13 |
| reserve amount | dec | 15 |
| contact email | str | 80 |
| container count | int | 5 |
| vessel name | str | 40 |
| created ts | ts | 26 |

Owner: Claims team.

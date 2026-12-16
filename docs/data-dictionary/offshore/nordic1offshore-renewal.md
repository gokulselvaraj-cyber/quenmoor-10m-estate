# Nordic1Offshore Renewal

Every change to a nordic1offshore renewal is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the nordic1offshore renewal; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| renewal no | str | 12 |
| offshore ref | str | 10 |
| vessel name | str | 40 |
| sum insured | dec | 15 |
| voyage ref | str | 16 |
| broker ref | str | 14 |
| insured name | str | 60 |
| status code | code | 3 |
| lien flag | bool | 1 |

Owner: Operations team.

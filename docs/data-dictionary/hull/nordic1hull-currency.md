# Nordic1Hull Currency

Underwriting authority limits apply to the nordic1hull currency; amounts above the limit go to a referral queue.
Every change to a nordic1hull currency is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| currency no | str | 12 |
| hull ref | str | 10 |
| insured name | str | 60 |
| updated ts | ts | 26 |
| contact email | str | 80 |
| expiry date | date | 8 |
| broker ref | str | 14 |
| gross weight kg | dec | 11 |
| peril code | code | 4 |

Owner: Reinsurance team.

# Nordic1Fleet Payment

Every change to a nordic1fleet payment is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the nordic1fleet payment; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| fleet ref | str | 16 |
| reserve amount | dec | 15 |
| contact email | str | 80 |
| port of loading | str | 5 |
| insured name | str | 60 |
| peril code | code | 4 |
| broker ref | str | 14 |
| gross amount | dec | 15 |
| gross weight kg | dec | 11 |

Owner: Reinsurance team.

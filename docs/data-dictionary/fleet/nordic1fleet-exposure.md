# Nordic1Fleet Exposure

Every change to a nordic1fleet exposure is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the nordic1fleet exposure; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| fleet ref | str | 10 |
| tax amount | dec | 13 |
| surveyor ref | str | 12 |
| currency code | code | 3 |
| country code | code | 2 |
| lien flag | bool | 1 |
| priority | int | 3 |
| insured name | str | 60 |
| net amount | dec | 15 |
| cargo class | code | 4 |
| approved flag | bool | 1 |
| effective date | date | 8 |
| gross amount | dec | 15 |

Owner: Operations team.

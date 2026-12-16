# Amer1Fleet Bordereau

Every change to a amer1fleet bordereau is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the amer1fleet bordereau; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| fleet ref | str | 16 |
| peril code | code | 4 |
| surveyor ref | str | 12 |
| cargo class | code | 4 |
| approved flag | bool | 1 |
| currency code | code | 3 |
| contact email | str | 80 |
| vessel name | str | 40 |
| treaty ref | str | 12 |
| deductible amount | dec | 15 |
| sum insured | dec | 15 |
| tax amount | dec | 13 |

Owner: Finance team.

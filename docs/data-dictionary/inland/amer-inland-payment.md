# Amer Inland Payment

The nightly batch picks up open amer inland payment records and carries them into the bordereau extract.
Underwriting authority limits apply to the amer inland payment; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| inland ref | str | 16 |
| deductible amount | dec | 15 |
| sum insured | dec | 15 |
| cargo class | code | 4 |
| container count | int | 5 |
| gross weight kg | dec | 11 |
| created by | str | 12 |
| expiry date | date | 8 |
| created ts | ts | 26 |
| tax amount | dec | 13 |
| port of loading | str | 5 |
| port of discharge | str | 5 |

Owner: Finance team.

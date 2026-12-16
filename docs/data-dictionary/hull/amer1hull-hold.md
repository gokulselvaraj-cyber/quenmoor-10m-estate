# Amer1Hull Hold

Every change to a amer1hull hold is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the amer1hull hold; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| hull ref | str | 16 |
| deductible amount | dec | 15 |
| port of loading | str | 5 |
| broker ref | str | 14 |
| gross weight kg | dec | 11 |
| voyage ref | str | 16 |
| currency code | code | 3 |
| peril code | code | 4 |
| expiry date | date | 8 |
| updated ts | ts | 26 |
| approved flag | bool | 1 |
| sum insured | dec | 15 |

Owner: Finance team.

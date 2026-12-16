# Levant2Cargo Vessel

Every change to a levant2cargo vessel is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the levant2cargo vessel; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| vessel no | str | 12 |
| cargo ref | str | 16 |
| treaty ref | str | 12 |
| peril code | code | 4 |
| status code | code | 3 |
| lien flag | bool | 1 |
| container count | int | 5 |
| deductible amount | dec | 15 |
| broker ref | str | 14 |
| updated ts | ts | 26 |
| cargo class | code | 4 |

Owner: Finance team.

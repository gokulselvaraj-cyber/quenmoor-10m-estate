# Nordic Offshore Treaty

Every change to a nordic offshore treaty is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the nordic offshore treaty; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| treaty no | str | 12 |
| offshore ref | str | 12 |
| container count | int | 5 |
| lien flag | bool | 1 |
| rate pct | dec | 7 |
| reserve amount | dec | 15 |
| currency code | code | 3 |
| insured name | str | 60 |
| updated ts | ts | 26 |
| treaty ref | str | 12 |
| status code | code | 3 |
| voyage ref | str | 16 |

Owner: Reinsurance team.

# Amer1Cargo Manifest

Underwriting authority limits apply to the amer1cargo manifest; amounts above the limit go to a referral queue.
Every change to a amer1cargo manifest is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| cargo ref | str | 16 |
| voyage ref | str | 16 |
| status code | code | 3 |
| reserve amount | dec | 15 |
| lien flag | bool | 1 |
| gross amount | dec | 15 |
| deductible amount | dec | 15 |
| cancelled flag | bool | 1 |
| tax amount | dec | 13 |

Owner: Finance team.

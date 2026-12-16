# Amer1Cargo Document

Every change to a amer1cargo document is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the amer1cargo document; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| cargo ref | str | 16 |
| container count | int | 5 |
| gross amount | dec | 15 |
| net amount | dec | 15 |
| port of discharge | str | 5 |
| approved flag | bool | 1 |
| currency code | code | 3 |
| country code | code | 2 |
| gross weight kg | dec | 11 |
| lien flag | bool | 1 |

Owner: Finance team.

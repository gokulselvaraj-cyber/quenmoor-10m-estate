# Amer1Cargo Peril

Every change to a amer1cargo peril is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the amer1cargo peril; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| cargo ref | str | 16 |
| approved flag | bool | 1 |
| gross weight kg | dec | 11 |
| voyage ref | str | 16 |
| remarks | str | 120 |
| port of discharge | str | 5 |
| lien flag | bool | 1 |
| contact email | str | 80 |
| updated ts | ts | 26 |
| broker ref | str | 14 |
| status code | code | 3 |
| cargo class | code | 4 |
| created by | str | 12 |

Owner: Finance team.

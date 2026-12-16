# Amer1Offshore Reserve

Every change to a amer1offshore reserve is written to the audit table with the user id and a timestamp.
Every change to a amer1offshore reserve is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| offshore ref | str | 10 |
| gross amount | dec | 15 |
| remarks | str | 120 |
| created ts | ts | 26 |
| insured name | str | 60 |
| reserve amount | dec | 15 |
| updated ts | ts | 26 |
| expiry date | date | 8 |
| net amount | dec | 15 |
| status code | code | 3 |
| treaty ref | str | 12 |
| lien flag | bool | 1 |

Owner: Underwriting team.

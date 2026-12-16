# Amer1Transit Reserve

The nightly batch picks up open amer1transit reserve records and carries them into the bordereau extract.
Every change to a amer1transit reserve is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| transit ref | str | 10 |
| gross amount | dec | 15 |
| voyage ref | str | 16 |
| reserve amount | dec | 15 |
| port of discharge | str | 5 |
| deductible amount | dec | 15 |
| rate pct | dec | 7 |
| expiry date | date | 8 |
| net amount | dec | 15 |
| updated ts | ts | 26 |
| created ts | ts | 26 |
| broker ref | str | 14 |
| lien flag | bool | 1 |

Owner: Finance team.

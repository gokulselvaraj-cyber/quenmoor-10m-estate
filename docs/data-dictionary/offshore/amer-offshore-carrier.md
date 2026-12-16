# Amer Offshore Carrier

The nightly batch picks up open amer offshore carrier records and carries them into the bordereau extract.
Every change to a amer offshore carrier is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| offshore ref | str | 16 |
| created ts | ts | 26 |
| broker ref | str | 14 |
| status code | code | 3 |
| deductible amount | dec | 15 |
| updated ts | ts | 26 |
| expiry date | date | 8 |
| gross amount | dec | 15 |
| lien flag | bool | 1 |
| port of loading | str | 5 |
| treaty ref | str | 12 |

Owner: Underwriting team.

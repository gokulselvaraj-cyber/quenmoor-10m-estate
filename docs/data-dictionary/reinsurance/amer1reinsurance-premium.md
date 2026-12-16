# Amer1Reinsurance Premium

Every change to a amer1reinsurance premium is written to the audit table with the user id and a timestamp.
The amer1reinsurance premium is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| premium no | str | 12 |
| reinsurance ref | str | 16 |
| peril code | code | 4 |
| surveyor ref | str | 12 |
| created ts | ts | 26 |
| broker ref | str | 14 |
| voyage ref | str | 16 |
| lien flag | bool | 1 |
| reserve amount | dec | 15 |
| tax amount | dec | 13 |
| treaty ref | str | 12 |

Owner: Underwriting team.

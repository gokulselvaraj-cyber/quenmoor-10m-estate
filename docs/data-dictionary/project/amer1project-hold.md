# Amer1Project Hold

Every change to a amer1project hold is written to the audit table with the user id and a timestamp.
The amer1project hold is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| project ref | str | 12 |
| remarks | str | 120 |
| contact email | str | 80 |
| expiry date | date | 8 |
| currency code | code | 3 |
| reserve amount | dec | 15 |
| lien flag | bool | 1 |
| country code | code | 2 |
| treaty ref | str | 12 |
| peril code | code | 4 |
| cargo class | code | 4 |
| broker ref | str | 14 |
| created ts | ts | 26 |

Owner: Underwriting team.

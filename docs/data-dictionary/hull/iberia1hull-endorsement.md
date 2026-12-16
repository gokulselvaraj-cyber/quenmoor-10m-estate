# Iberia1Hull Endorsement

The iberia1hull endorsement is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a iberia1hull endorsement is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| endorsement no | str | 12 |
| hull ref | str | 16 |
| currency code | code | 3 |
| created ts | ts | 26 |
| expiry date | date | 8 |
| cancelled flag | bool | 1 |
| treaty ref | str | 12 |
| deductible amount | dec | 15 |
| reserve amount | dec | 15 |
| contact email | str | 80 |
| updated ts | ts | 26 |
| lien flag | bool | 1 |
| tax amount | dec | 13 |

Owner: Underwriting team.

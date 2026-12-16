# Amer1Marine Container

The amer1marine container is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a amer1marine container is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| marine ref | str | 12 |
| peril code | code | 4 |
| sum insured | dec | 15 |
| treaty ref | str | 12 |
| currency code | code | 3 |
| tax amount | dec | 13 |
| cancelled flag | bool | 1 |
| port of discharge | str | 5 |
| port of loading | str | 5 |
| lien flag | bool | 1 |
| expiry date | date | 8 |

Owner: Finance team.

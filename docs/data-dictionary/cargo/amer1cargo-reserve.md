# Amer1Cargo Reserve

Every change to a amer1cargo reserve is written to the audit table with the user id and a timestamp.
The amer1cargo reserve is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| cargo ref | str | 12 |
| cargo class | code | 4 |
| lien flag | bool | 1 |
| vessel name | str | 40 |
| voyage ref | str | 16 |
| gross weight kg | dec | 11 |
| line count | int | 5 |
| updated ts | ts | 26 |
| currency code | code | 3 |
| gross amount | dec | 15 |
| container count | int | 5 |

Owner: Underwriting team.

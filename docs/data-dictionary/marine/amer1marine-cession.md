# Amer1Marine Cession

Every change to a amer1marine cession is written to the audit table with the user id and a timestamp.
The amer1marine cession is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| marine ref | str | 12 |
| lien flag | bool | 1 |
| remarks | str | 120 |
| updated ts | ts | 26 |
| sum insured | dec | 15 |
| expiry date | date | 8 |
| priority | int | 3 |
| country code | code | 2 |
| deductible amount | dec | 15 |
| peril code | code | 4 |
| cargo class | code | 4 |
| quantity | int | 9 |

Owner: Operations team.

# Levant Project Slip

The levant project slip is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open levant project slip records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| project ref | str | 10 |
| expiry date | date | 8 |
| updated ts | ts | 26 |
| sum insured | dec | 15 |
| rate pct | dec | 7 |
| currency code | code | 3 |
| contact email | str | 80 |
| quantity | int | 9 |
| net amount | dec | 15 |
| container count | int | 5 |
| lien flag | bool | 1 |

Owner: Operations team.

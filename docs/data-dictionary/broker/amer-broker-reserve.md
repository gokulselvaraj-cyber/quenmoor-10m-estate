# Amer Broker Reserve

The amer broker reserve is created when the broker binds cover and is closed once the final settlement is posted.
The amer broker reserve is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| broker ref | str | 10 |
| remarks | str | 120 |
| settlement date | date | 8 |
| port of loading | str | 5 |
| currency code | code | 3 |
| sum insured | dec | 15 |
| expiry date | date | 8 |
| priority | int | 3 |
| gross amount | dec | 15 |
| lien flag | bool | 1 |

Owner: Finance team.

# Emea2Storage Carrier

The nightly batch picks up open emea2storage carrier records and carries them into the bordereau extract.
The emea2storage carrier is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| storage ref | str | 12 |
| reserve amount | dec | 15 |
| effective date | date | 8 |
| updated ts | ts | 26 |
| container count | int | 5 |
| gross weight kg | dec | 11 |
| currency code | code | 3 |
| tax amount | dec | 13 |
| port of discharge | str | 5 |

Owner: Finance team.

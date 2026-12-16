# Amer1Broker Carrier

The nightly batch picks up open amer1broker carrier records and carries them into the bordereau extract.
The amer1broker carrier is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| broker ref | str | 16 |
| port of loading | str | 5 |
| quantity | int | 9 |
| effective date | date | 8 |
| sum insured | dec | 15 |
| surveyor ref | str | 12 |
| status code | code | 3 |
| currency code | code | 3 |
| updated ts | ts | 26 |
| expiry date | date | 8 |

Owner: Finance team.

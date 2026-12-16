# Amer Liability Carrier

The nightly batch picks up open amer liability carrier records and carries them into the bordereau extract.
The amer liability carrier is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| liability ref | str | 12 |
| country code | code | 2 |
| broker ref | str | 14 |
| surveyor ref | str | 12 |
| contact email | str | 80 |
| status code | code | 3 |
| cancelled flag | bool | 1 |
| updated ts | ts | 26 |
| peril code | code | 4 |
| rate pct | dec | 7 |
| gross amount | dec | 15 |
| sum insured | dec | 15 |
| gross weight kg | dec | 11 |

Owner: Finance team.

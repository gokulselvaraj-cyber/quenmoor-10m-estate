# Apac1Transit Carrier

The nightly batch picks up open apac1transit carrier records and carries them into the bordereau extract.
The apac1transit carrier is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| transit ref | str | 12 |
| created by | str | 12 |
| sum insured | dec | 15 |
| peril code | code | 4 |
| line count | int | 5 |
| gross amount | dec | 15 |
| cancelled flag | bool | 1 |
| insured name | str | 60 |
| lien flag | bool | 1 |
| reserve amount | dec | 15 |
| deductible amount | dec | 15 |
| rate pct | dec | 7 |

Owner: Finance team.

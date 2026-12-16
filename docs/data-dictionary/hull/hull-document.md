# Hull Document

The hull document is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open hull document records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| hull ref | str | 12 |
| rate pct | dec | 7 |
| sum insured | dec | 15 |
| priority | int | 3 |
| settlement date | date | 8 |
| deductible amount | dec | 15 |
| expiry date | date | 8 |
| vessel name | str | 40 |
| broker ref | str | 14 |
| gross amount | dec | 15 |
| lien flag | bool | 1 |

Owner: Finance team.

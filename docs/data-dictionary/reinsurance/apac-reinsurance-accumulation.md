# Apac Reinsurance Accumulation

The nightly batch picks up open apac reinsurance accumulation records and carries them into the bordereau extract.
The apac reinsurance accumulation is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| reinsurance ref | str | 12 |
| gross weight kg | dec | 11 |
| vessel name | str | 40 |
| updated ts | ts | 26 |
| reserve amount | dec | 15 |
| surveyor ref | str | 12 |
| sum insured | dec | 15 |
| currency code | code | 3 |
| created by | str | 12 |
| broker ref | str | 14 |
| effective date | date | 8 |
| remarks | str | 120 |
| tax amount | dec | 13 |

Owner: Finance team.

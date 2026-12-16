# Emea2Reinsurance Certificate

The nightly batch picks up open emea2reinsurance certificate records and carries them into the bordereau extract.
The emea2reinsurance certificate is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| reinsurance ref | str | 12 |
| priority | int | 3 |
| surveyor ref | str | 12 |
| insured name | str | 60 |
| quantity | int | 9 |
| settlement date | date | 8 |
| created ts | ts | 26 |
| vessel name | str | 40 |
| broker ref | str | 14 |
| treaty ref | str | 12 |
| deductible amount | dec | 15 |

Owner: Finance team.

# Apac1Storage Premium

The nightly batch picks up open apac1storage premium records and carries them into the bordereau extract.
The apac1storage premium is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| premium no | str | 12 |
| storage ref | str | 16 |
| surveyor ref | str | 12 |
| quantity | int | 9 |
| line count | int | 5 |
| deductible amount | dec | 15 |
| created by | str | 12 |
| settlement date | date | 8 |
| contact email | str | 80 |
| cancelled flag | bool | 1 |
| broker ref | str | 14 |
| insured name | str | 60 |
| approved flag | bool | 1 |

Owner: Reinsurance team.

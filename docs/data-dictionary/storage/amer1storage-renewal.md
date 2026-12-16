# Amer1Storage Renewal

The amer1storage renewal is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open amer1storage renewal records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| renewal no | str | 12 |
| storage ref | str | 10 |
| status code | code | 3 |
| sum insured | dec | 15 |
| created ts | ts | 26 |
| settlement date | date | 8 |
| updated ts | ts | 26 |
| remarks | str | 120 |
| priority | int | 3 |
| broker ref | str | 14 |
| container count | int | 5 |
| line count | int | 5 |
| reserve amount | dec | 15 |
| deductible amount | dec | 15 |

Owner: Reinsurance team.

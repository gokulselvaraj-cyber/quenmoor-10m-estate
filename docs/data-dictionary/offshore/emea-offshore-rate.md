# Emea Offshore Rate

The emea offshore rate is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open emea offshore rate records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| offshore ref | str | 16 |
| status code | code | 3 |
| quantity | int | 9 |
| tax amount | dec | 13 |
| treaty ref | str | 12 |
| sum insured | dec | 15 |
| reserve amount | dec | 15 |
| settlement date | date | 8 |
| surveyor ref | str | 12 |
| priority | int | 3 |

Owner: Underwriting team.

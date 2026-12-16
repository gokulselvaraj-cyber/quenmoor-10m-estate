# Apac Fleet Salvage

The apac fleet salvage is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open apac fleet salvage records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| salvage no | str | 12 |
| fleet ref | str | 10 |
| deductible amount | dec | 15 |
| voyage ref | str | 16 |
| peril code | code | 4 |
| status code | code | 3 |
| treaty ref | str | 12 |
| net amount | dec | 15 |
| sum insured | dec | 15 |

Owner: Underwriting team.

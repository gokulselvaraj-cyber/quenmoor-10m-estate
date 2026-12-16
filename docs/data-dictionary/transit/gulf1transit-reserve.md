# Gulf1Transit Reserve

The gulf1transit reserve is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open gulf1transit reserve records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| transit ref | str | 12 |
| quantity | int | 9 |
| port of loading | str | 5 |
| peril code | code | 4 |
| deductible amount | dec | 15 |
| voyage ref | str | 16 |
| sum insured | dec | 15 |
| tax amount | dec | 13 |

Owner: Reinsurance team.

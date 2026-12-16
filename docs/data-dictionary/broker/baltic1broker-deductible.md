# Baltic1Broker Deductible

The baltic1broker deductible is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open baltic1broker deductible records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| broker ref | str | 16 |
| status code | code | 3 |
| peril code | code | 4 |
| country code | code | 2 |
| line count | int | 5 |
| cargo class | code | 4 |
| net amount | dec | 15 |
| lien flag | bool | 1 |
| expiry date | date | 8 |

Owner: Reinsurance team.

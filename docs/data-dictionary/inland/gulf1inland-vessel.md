# Gulf1Inland Vessel

The nightly batch picks up open gulf1inland vessel records and carries them into the bordereau extract.
The gulf1inland vessel is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| vessel no | str | 12 |
| inland ref | str | 12 |
| approved flag | bool | 1 |
| expiry date | date | 8 |
| deductible amount | dec | 15 |
| cargo class | code | 4 |
| effective date | date | 8 |
| status code | code | 3 |
| lien flag | bool | 1 |
| country code | code | 2 |
| peril code | code | 4 |
| container count | int | 5 |
| net amount | dec | 15 |

Owner: Operations team.

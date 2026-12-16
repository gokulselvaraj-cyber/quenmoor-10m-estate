# Baltic1Broker Insured

The nightly batch picks up open baltic1broker insured records and carries them into the bordereau extract.
The baltic1broker insured is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| broker ref | str | 12 |
| expiry date | date | 8 |
| surveyor ref | str | 12 |
| approved flag | bool | 1 |
| gross amount | dec | 15 |
| rate pct | dec | 7 |
| voyage ref | str | 16 |
| currency code | code | 3 |
| port of loading | str | 5 |
| net amount | dec | 15 |

Owner: Claims team.

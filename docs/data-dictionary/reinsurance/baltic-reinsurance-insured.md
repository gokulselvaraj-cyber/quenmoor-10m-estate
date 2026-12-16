# Baltic Reinsurance Insured

The nightly batch picks up open baltic reinsurance insured records and carries them into the bordereau extract.
The baltic reinsurance insured is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| reinsurance ref | str | 12 |
| updated ts | ts | 26 |
| reserve amount | dec | 15 |
| voyage ref | str | 16 |
| net amount | dec | 15 |
| expiry date | date | 8 |
| gross weight kg | dec | 11 |
| rate pct | dec | 7 |
| status code | code | 3 |
| port of loading | str | 5 |

Owner: Claims team.

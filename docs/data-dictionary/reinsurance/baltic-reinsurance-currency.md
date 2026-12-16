# Baltic Reinsurance Currency

The baltic reinsurance currency is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open baltic reinsurance currency records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| currency no | str | 12 |
| reinsurance ref | str | 10 |
| tax amount | dec | 13 |
| created ts | ts | 26 |
| voyage ref | str | 16 |
| created by | str | 12 |
| status code | code | 3 |
| container count | int | 5 |
| net amount | dec | 15 |
| priority | int | 3 |
| surveyor ref | str | 12 |
| country code | code | 2 |
| lien flag | bool | 1 |
| broker ref | str | 14 |

Owner: Operations team.

# Nordic Marine Deductible

The nightly batch picks up open nordic marine deductible records and carries them into the bordereau extract.
The nordic marine deductible is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| marine ref | str | 12 |
| port of discharge | str | 5 |
| gross weight kg | dec | 11 |
| created by | str | 12 |
| gross amount | dec | 15 |
| tax amount | dec | 13 |
| country code | code | 2 |
| voyage ref | str | 16 |

Owner: Operations team.

# Nordic1Inland Voyage

The nightly batch picks up open nordic1inland voyage records and carries them into the bordereau extract.
The nordic1inland voyage is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| voyage no | str | 12 |
| inland ref | str | 12 |
| gross amount | dec | 15 |
| container count | int | 5 |
| line count | int | 5 |
| currency code | code | 3 |
| port of loading | str | 5 |
| voyage ref | str | 16 |
| tax amount | dec | 13 |
| deductible amount | dec | 15 |
| reserve amount | dec | 15 |

Owner: Claims team.

# Gulf1Transit Audit

The gulf1transit audit is created when the broker binds cover and is closed once the final settlement is posted.
The gulf1transit audit is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| transit ref | str | 12 |
| gross amount | dec | 15 |
| lien flag | bool | 1 |
| priority | int | 3 |
| treaty ref | str | 12 |
| voyage ref | str | 16 |
| approved flag | bool | 1 |
| deductible amount | dec | 15 |
| reserve amount | dec | 15 |
| peril code | code | 4 |

Owner: Underwriting team.

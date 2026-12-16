# Gulf1Fleet Reserve

The nightly batch picks up open gulf1fleet reserve records and carries them into the bordereau extract.
The gulf1fleet reserve is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| fleet ref | str | 12 |
| priority | int | 3 |
| gross amount | dec | 15 |
| lien flag | bool | 1 |
| peril code | code | 4 |
| treaty ref | str | 12 |
| port of discharge | str | 5 |
| vessel name | str | 40 |
| container count | int | 5 |
| deductible amount | dec | 15 |
| effective date | date | 8 |

Owner: Underwriting team.

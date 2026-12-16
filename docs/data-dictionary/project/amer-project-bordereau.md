# Amer Project Bordereau

The amer project bordereau is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open amer project bordereau records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| project ref | str | 12 |
| approved flag | bool | 1 |
| created by | str | 12 |
| status code | code | 3 |
| tax amount | dec | 13 |
| created ts | ts | 26 |
| port of discharge | str | 5 |
| gross amount | dec | 15 |
| vessel name | str | 40 |
| remarks | str | 120 |
| deductible amount | dec | 15 |

Owner: Reinsurance team.

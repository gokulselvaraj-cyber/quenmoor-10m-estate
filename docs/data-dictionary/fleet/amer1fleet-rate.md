# Amer1Fleet Rate

The amer1fleet rate is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open amer1fleet rate records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| fleet ref | str | 10 |
| deductible amount | dec | 15 |
| reserve amount | dec | 15 |
| port of loading | str | 5 |
| priority | int | 3 |
| cancelled flag | bool | 1 |
| updated ts | ts | 26 |
| gross weight kg | dec | 11 |
| gross amount | dec | 15 |
| voyage ref | str | 16 |
| effective date | date | 8 |
| created by | str | 12 |
| treaty ref | str | 12 |

Owner: Finance team.

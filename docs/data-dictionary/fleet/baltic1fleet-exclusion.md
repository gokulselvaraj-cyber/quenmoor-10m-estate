# Baltic1Fleet Exclusion

The nightly batch picks up open baltic1fleet exclusion records and carries them into the bordereau extract.
The baltic1fleet exclusion is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| fleet ref | str | 16 |
| port of loading | str | 5 |
| approved flag | bool | 1 |
| surveyor ref | str | 12 |
| gross weight kg | dec | 11 |
| deductible amount | dec | 15 |
| effective date | date | 8 |
| port of discharge | str | 5 |
| broker ref | str | 14 |
| status code | code | 3 |
| peril code | code | 4 |

Owner: Operations team.

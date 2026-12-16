# Gulf Broker Salvage

The gulf broker salvage is created when the broker binds cover and is closed once the final settlement is posted.
The gulf broker salvage is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| salvage no | str | 12 |
| broker ref | str | 16 |
| port of loading | str | 5 |
| created ts | ts | 26 |
| status code | code | 3 |
| contact email | str | 80 |
| insured name | str | 60 |
| vessel name | str | 40 |
| deductible amount | dec | 15 |
| net amount | dec | 15 |
| approved flag | bool | 1 |

Owner: Operations team.

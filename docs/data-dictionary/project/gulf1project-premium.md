# Gulf1Project Premium

The gulf1project premium is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open gulf1project premium records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| premium no | str | 12 |
| project ref | str | 12 |
| port of loading | str | 5 |
| contact email | str | 80 |
| status code | code | 3 |
| lien flag | bool | 1 |
| vessel name | str | 40 |
| gross weight kg | dec | 11 |
| deductible amount | dec | 15 |
| quantity | int | 9 |

Owner: Underwriting team.

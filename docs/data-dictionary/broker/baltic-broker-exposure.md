# Baltic Broker Exposure

The nightly batch picks up open baltic broker exposure records and carries them into the bordereau extract.
The baltic broker exposure is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| broker ref | str | 12 |
| contact email | str | 80 |
| insured name | str | 60 |
| reserve amount | dec | 15 |
| priority | int | 3 |
| expiry date | date | 8 |
| settlement date | date | 8 |
| port of loading | str | 5 |
| deductible amount | dec | 15 |
| port of discharge | str | 5 |
| effective date | date | 8 |
| peril code | code | 4 |
| created ts | ts | 26 |

Owner: Reinsurance team.

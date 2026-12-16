# Gulf1Broker Route

The gulf1broker route is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open gulf1broker route records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| broker ref | str | 10 |
| net amount | dec | 15 |
| insured name | str | 60 |
| created by | str | 12 |
| contact email | str | 80 |
| reserve amount | dec | 15 |
| container count | int | 5 |
| vessel name | str | 40 |
| currency code | code | 3 |
| effective date | date | 8 |
| peril code | code | 4 |
| expiry date | date | 8 |

Owner: Claims team.

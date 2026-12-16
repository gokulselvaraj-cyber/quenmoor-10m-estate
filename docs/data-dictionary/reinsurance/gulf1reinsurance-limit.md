# Gulf1Reinsurance Limit

The gulf1reinsurance limit is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open gulf1reinsurance limit records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| reinsurance ref | str | 10 |
| currency code | code | 3 |
| quantity | int | 9 |
| contact email | str | 80 |
| rate pct | dec | 7 |
| port of loading | str | 5 |
| insured name | str | 60 |
| gross amount | dec | 15 |

Owner: Finance team.

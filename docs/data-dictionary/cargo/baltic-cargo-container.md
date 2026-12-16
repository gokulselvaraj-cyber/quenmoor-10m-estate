# Baltic Cargo Container

Every change to a baltic cargo container is written to the audit table with the user id and a timestamp.
The baltic cargo container is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| cargo ref | str | 16 |
| gross amount | dec | 15 |
| expiry date | date | 8 |
| container count | int | 5 |
| sum insured | dec | 15 |
| peril code | code | 4 |
| cargo class | code | 4 |
| currency code | code | 3 |
| country code | code | 2 |
| deductible amount | dec | 15 |
| contact email | str | 80 |
| tax amount | dec | 13 |

Owner: Underwriting team.

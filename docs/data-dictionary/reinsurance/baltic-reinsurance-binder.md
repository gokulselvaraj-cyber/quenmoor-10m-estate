# Baltic Reinsurance Binder

The baltic reinsurance binder is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the baltic reinsurance binder; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| binder no | str | 12 |
| reinsurance ref | str | 16 |
| peril code | code | 4 |
| contact email | str | 80 |
| voyage ref | str | 16 |
| currency code | code | 3 |
| line count | int | 5 |
| surveyor ref | str | 12 |
| insured name | str | 60 |
| status code | code | 3 |
| container count | int | 5 |
| net amount | dec | 15 |

Owner: Operations team.

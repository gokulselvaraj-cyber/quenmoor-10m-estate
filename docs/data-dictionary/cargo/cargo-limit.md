# Cargo Limit

The cargo limit is created when the broker binds cover and is closed once the final settlement is posted.
The cargo limit is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| cargo ref | str | 10 |
| country code | code | 2 |
| insured name | str | 60 |
| line count | int | 5 |
| tax amount | dec | 13 |
| cancelled flag | bool | 1 |
| status code | code | 3 |
| contact email | str | 80 |
| vessel name | str | 40 |
| sum insured | dec | 15 |

Owner: Reinsurance team.

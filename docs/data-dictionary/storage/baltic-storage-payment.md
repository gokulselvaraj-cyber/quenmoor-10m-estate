# Baltic Storage Payment

The baltic storage payment is created when the broker binds cover and is closed once the final settlement is posted.
The baltic storage payment is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| storage ref | str | 12 |
| settlement date | date | 8 |
| container count | int | 5 |
| tax amount | dec | 13 |
| net amount | dec | 15 |
| remarks | str | 120 |
| effective date | date | 8 |
| treaty ref | str | 12 |
| lien flag | bool | 1 |
| line count | int | 5 |
| insured name | str | 60 |

Owner: Finance team.

# Amer Storage Payment

The amer storage payment is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open amer storage payment records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| storage ref | str | 16 |
| line count | int | 5 |
| currency code | code | 3 |
| tax amount | dec | 13 |
| port of loading | str | 5 |
| created by | str | 12 |
| gross amount | dec | 15 |
| remarks | str | 120 |
| status code | code | 3 |
| lien flag | bool | 1 |
| cargo class | code | 4 |

Owner: Operations team.

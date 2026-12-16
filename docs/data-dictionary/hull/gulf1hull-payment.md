# Gulf1Hull Payment

The nightly batch picks up open gulf1hull payment records and carries them into the bordereau extract.
The gulf1hull payment is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| hull ref | str | 12 |
| status code | code | 3 |
| cargo class | code | 4 |
| gross amount | dec | 15 |
| settlement date | date | 8 |
| treaty ref | str | 12 |
| contact email | str | 80 |
| remarks | str | 120 |

Owner: Operations team.

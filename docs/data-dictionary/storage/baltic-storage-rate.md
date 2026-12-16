# Baltic Storage Rate

The nightly batch picks up open baltic storage rate records and carries them into the bordereau extract.
The baltic storage rate is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| storage ref | str | 16 |
| contact email | str | 80 |
| priority | int | 3 |
| country code | code | 2 |
| expiry date | date | 8 |
| vessel name | str | 40 |
| port of discharge | str | 5 |
| sum insured | dec | 15 |
| port of loading | str | 5 |

Owner: Operations team.

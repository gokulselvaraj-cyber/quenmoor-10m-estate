# Nordic Liability Rate

The nordic liability rate is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the nordic liability rate; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| liability ref | str | 12 |
| peril code | code | 4 |
| currency code | code | 3 |
| created by | str | 12 |
| gross amount | dec | 15 |
| country code | code | 2 |
| voyage ref | str | 16 |
| surveyor ref | str | 12 |
| effective date | date | 8 |

Owner: Underwriting team.

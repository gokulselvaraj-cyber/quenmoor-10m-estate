# Baltic Cargo Journal

The baltic cargo journal is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the baltic cargo journal; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| cargo ref | str | 10 |
| voyage ref | str | 16 |
| net amount | dec | 15 |
| status code | code | 3 |
| settlement date | date | 8 |
| priority | int | 3 |
| port of discharge | str | 5 |
| remarks | str | 120 |
| reserve amount | dec | 15 |
| vessel name | str | 40 |
| deductible amount | dec | 15 |
| expiry date | date | 8 |
| surveyor ref | str | 12 |

Owner: Reinsurance team.

# Nordic1Cargo Coverage

The nordic1cargo coverage is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the nordic1cargo coverage; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| coverage no | str | 12 |
| cargo ref | str | 10 |
| settlement date | date | 8 |
| country code | code | 2 |
| surveyor ref | str | 12 |
| line count | int | 5 |
| port of discharge | str | 5 |
| approved flag | bool | 1 |
| priority | int | 3 |
| vessel name | str | 40 |
| sum insured | dec | 15 |
| expiry date | date | 8 |
| voyage ref | str | 16 |

Owner: Operations team.

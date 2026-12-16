# Storage Journal

The storage journal is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the storage journal; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| storage ref | str | 10 |
| settlement date | date | 8 |
| approved flag | bool | 1 |
| remarks | str | 120 |
| lien flag | bool | 1 |
| port of loading | str | 5 |
| gross amount | dec | 15 |
| cargo class | code | 4 |
| insured name | str | 60 |
| status code | code | 3 |
| surveyor ref | str | 12 |

Owner: Operations team.

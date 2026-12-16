# Nordic1Cargo Binder

Underwriting authority limits apply to the nordic1cargo binder; amounts above the limit go to a referral queue.
The nightly batch picks up open nordic1cargo binder records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| binder no | str | 12 |
| cargo ref | str | 12 |
| port of loading | str | 5 |
| remarks | str | 120 |
| priority | int | 3 |
| gross weight kg | dec | 11 |
| vessel name | str | 40 |
| voyage ref | str | 16 |
| status code | code | 3 |
| gross amount | dec | 15 |
| net amount | dec | 15 |
| cargo class | code | 4 |
| peril code | code | 4 |

Owner: Claims team.

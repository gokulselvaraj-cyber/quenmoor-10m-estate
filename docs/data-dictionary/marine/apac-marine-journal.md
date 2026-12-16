# Apac Marine Journal

Underwriting authority limits apply to the apac marine journal; amounts above the limit go to a referral queue.
The nightly batch picks up open apac marine journal records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| marine ref | str | 10 |
| remarks | str | 120 |
| cargo class | code | 4 |
| deductible amount | dec | 15 |
| currency code | code | 3 |
| voyage ref | str | 16 |
| approved flag | bool | 1 |
| settlement date | date | 8 |
| cancelled flag | bool | 1 |
| peril code | code | 4 |
| created ts | ts | 26 |
| rate pct | dec | 7 |

Owner: Claims team.

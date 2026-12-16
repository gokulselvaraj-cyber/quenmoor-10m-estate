# Apac Cargo Renewal

The nightly batch picks up open apac cargo renewal records and carries them into the bordereau extract.
Underwriting authority limits apply to the apac cargo renewal; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| renewal no | str | 12 |
| cargo ref | str | 10 |
| peril code | code | 4 |
| tax amount | dec | 13 |
| currency code | code | 3 |
| line count | int | 5 |
| port of loading | str | 5 |
| surveyor ref | str | 12 |
| cargo class | code | 4 |
| created ts | ts | 26 |
| approved flag | bool | 1 |
| remarks | str | 120 |
| priority | int | 3 |
| cancelled flag | bool | 1 |

Owner: Finance team.

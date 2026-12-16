# Amer Inland Coverage

Underwriting authority limits apply to the amer inland coverage; amounts above the limit go to a referral queue.
The nightly batch picks up open amer inland coverage records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| coverage no | str | 12 |
| inland ref | str | 10 |
| peril code | code | 4 |
| approved flag | bool | 1 |
| line count | int | 5 |
| net amount | dec | 15 |
| port of loading | str | 5 |
| gross weight kg | dec | 11 |
| country code | code | 2 |
| priority | int | 3 |
| gross amount | dec | 15 |
| currency code | code | 3 |

Owner: Finance team.

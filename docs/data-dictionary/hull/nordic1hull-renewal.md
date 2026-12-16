# Nordic1Hull Renewal

Underwriting authority limits apply to the nordic1hull renewal; amounts above the limit go to a referral queue.
The nightly batch picks up open nordic1hull renewal records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| renewal no | str | 12 |
| hull ref | str | 16 |
| currency code | code | 3 |
| port of loading | str | 5 |
| approved flag | bool | 1 |
| quantity | int | 9 |
| peril code | code | 4 |
| cargo class | code | 4 |
| created ts | ts | 26 |
| line count | int | 5 |
| voyage ref | str | 16 |
| tax amount | dec | 13 |

Owner: Claims team.

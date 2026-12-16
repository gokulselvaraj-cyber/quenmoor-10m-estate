# Baltic1Hull Premium

Every change to a baltic1hull premium is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the baltic1hull premium; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| premium no | str | 12 |
| hull ref | str | 12 |
| remarks | str | 120 |
| approved flag | bool | 1 |
| currency code | code | 3 |
| created by | str | 12 |
| country code | code | 2 |
| tax amount | dec | 13 |
| status code | code | 3 |
| quantity | int | 9 |
| settlement date | date | 8 |
| peril code | code | 4 |
| cargo class | code | 4 |
| effective date | date | 8 |

Owner: Claims team.

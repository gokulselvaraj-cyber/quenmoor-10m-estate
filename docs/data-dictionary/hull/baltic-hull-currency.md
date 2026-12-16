# Baltic Hull Currency

Every change to a baltic hull currency is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the baltic hull currency; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| currency no | str | 12 |
| hull ref | str | 12 |
| cargo class | code | 4 |
| reserve amount | dec | 15 |
| approved flag | bool | 1 |
| line count | int | 5 |
| created ts | ts | 26 |
| broker ref | str | 14 |
| country code | code | 2 |
| contact email | str | 80 |

Owner: Reinsurance team.

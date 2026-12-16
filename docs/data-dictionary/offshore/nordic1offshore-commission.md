# Nordic1Offshore Commission

Every change to a nordic1offshore commission is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the nordic1offshore commission; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| commission no | str | 12 |
| offshore ref | str | 12 |
| vessel name | str | 40 |
| reserve amount | dec | 15 |
| approved flag | bool | 1 |
| created by | str | 12 |
| voyage ref | str | 16 |
| expiry date | date | 8 |
| priority | int | 3 |
| lien flag | bool | 1 |
| rate pct | dec | 7 |
| deductible amount | dec | 15 |
| quantity | int | 9 |

Owner: Claims team.

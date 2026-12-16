# Nordic1Offshore Lineslip

Underwriting authority limits apply to the nordic1offshore lineslip; amounts above the limit go to a referral queue.
Every change to a nordic1offshore lineslip is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| offshore ref | str | 12 |
| expiry date | date | 8 |
| updated ts | ts | 26 |
| cargo class | code | 4 |
| rate pct | dec | 7 |
| peril code | code | 4 |
| voyage ref | str | 16 |
| approved flag | bool | 1 |
| lien flag | bool | 1 |
| quantity | int | 9 |

Owner: Claims team.

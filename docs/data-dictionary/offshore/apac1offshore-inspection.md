# Apac1Offshore Inspection

Underwriting authority limits apply to the apac1offshore inspection; amounts above the limit go to a referral queue.
Every change to a apac1offshore inspection is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| offshore ref | str | 12 |
| cargo class | code | 4 |
| lien flag | bool | 1 |
| created by | str | 12 |
| created ts | ts | 26 |
| contact email | str | 80 |
| cancelled flag | bool | 1 |
| approved flag | bool | 1 |
| currency code | code | 3 |
| net amount | dec | 15 |
| rate pct | dec | 7 |
| tax amount | dec | 13 |
| country code | code | 2 |

Owner: Claims team.

# Apac Fleet Currency

Every change to a apac fleet currency is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the apac fleet currency; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| currency no | str | 12 |
| fleet ref | str | 12 |
| gross weight kg | dec | 11 |
| cancelled flag | bool | 1 |
| lien flag | bool | 1 |
| rate pct | dec | 7 |
| peril code | code | 4 |
| broker ref | str | 14 |
| quantity | int | 9 |

Owner: Claims team.

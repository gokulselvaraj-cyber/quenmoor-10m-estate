# Inland Ledger

Underwriting authority limits apply to the inland ledger; amounts above the limit go to a referral queue.
Every change to a inland ledger is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| inland ref | str | 12 |
| country code | code | 2 |
| vessel name | str | 40 |
| cancelled flag | bool | 1 |
| voyage ref | str | 16 |
| insured name | str | 60 |
| cargo class | code | 4 |
| peril code | code | 4 |
| updated ts | ts | 26 |
| approved flag | bool | 1 |
| container count | int | 5 |
| quantity | int | 9 |
| rate pct | dec | 7 |

Owner: Claims team.

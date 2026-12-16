# Levant Offshore Exposure

Underwriting authority limits apply to the levant offshore exposure; amounts above the limit go to a referral queue.
Every change to a levant offshore exposure is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| offshore ref | str | 10 |
| remarks | str | 120 |
| treaty ref | str | 12 |
| approved flag | bool | 1 |
| cancelled flag | bool | 1 |
| surveyor ref | str | 12 |
| insured name | str | 60 |
| rate pct | dec | 7 |
| peril code | code | 4 |
| updated ts | ts | 26 |
| contact email | str | 80 |
| line count | int | 5 |

Owner: Claims team.

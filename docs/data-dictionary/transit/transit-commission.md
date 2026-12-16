# Transit Commission

Underwriting authority limits apply to the transit commission; amounts above the limit go to a referral queue.
Every change to a transit commission is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| commission no | str | 12 |
| transit ref | str | 10 |
| gross weight kg | dec | 11 |
| surveyor ref | str | 12 |
| cancelled flag | bool | 1 |
| created by | str | 12 |
| updated ts | ts | 26 |
| rate pct | dec | 7 |
| lien flag | bool | 1 |
| port of loading | str | 5 |

Owner: Claims team.

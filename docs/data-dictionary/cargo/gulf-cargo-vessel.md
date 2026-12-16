# Gulf Cargo Vessel

Every change to a gulf cargo vessel is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the gulf cargo vessel; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| vessel no | str | 12 |
| cargo ref | str | 12 |
| reserve amount | dec | 15 |
| created ts | ts | 26 |
| port of discharge | str | 5 |
| container count | int | 5 |
| created by | str | 12 |
| net amount | dec | 15 |
| rate pct | dec | 7 |

Owner: Finance team.

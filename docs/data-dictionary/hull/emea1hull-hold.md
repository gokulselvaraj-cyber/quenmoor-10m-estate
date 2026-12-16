# Emea1Hull Hold

Every change to a emea1hull hold is written to the audit table with the user id and a timestamp.
Finance reconciles the emea1hull hold totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| hull ref | str | 10 |
| country code | code | 2 |
| updated ts | ts | 26 |
| created by | str | 12 |
| port of discharge | str | 5 |
| priority | int | 3 |
| cargo class | code | 4 |
| broker ref | str | 14 |
| net amount | dec | 15 |
| expiry date | date | 8 |
| surveyor ref | str | 12 |
| lien flag | bool | 1 |

Owner: Claims team.

# Emea1Hull Lineslip

Finance reconciles the emea1hull lineslip totals against the ledger at the end of each period.
Every change to a emea1hull lineslip is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| hull ref | str | 16 |
| reserve amount | dec | 15 |
| surveyor ref | str | 12 |
| lien flag | bool | 1 |
| gross amount | dec | 15 |
| country code | code | 2 |
| expiry date | date | 8 |
| created by | str | 12 |

Owner: Claims team.

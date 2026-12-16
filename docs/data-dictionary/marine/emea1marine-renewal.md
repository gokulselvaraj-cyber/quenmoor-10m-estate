# Emea1Marine Renewal

Finance reconciles the emea1marine renewal totals against the ledger at the end of each period.
Every change to a emea1marine renewal is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| renewal no | str | 12 |
| marine ref | str | 12 |
| expiry date | date | 8 |
| port of discharge | str | 5 |
| net amount | dec | 15 |
| reserve amount | dec | 15 |
| country code | code | 2 |
| voyage ref | str | 16 |
| cancelled flag | bool | 1 |
| status code | code | 3 |
| gross amount | dec | 15 |

Owner: Finance team.

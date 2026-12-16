# Baltic Hull Renewal

Every change to a baltic hull renewal is written to the audit table with the user id and a timestamp.
Finance reconciles the baltic hull renewal totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| renewal no | str | 12 |
| hull ref | str | 16 |
| cargo class | code | 4 |
| surveyor ref | str | 12 |
| reserve amount | dec | 15 |
| contact email | str | 80 |
| gross weight kg | dec | 11 |
| gross amount | dec | 15 |
| cancelled flag | bool | 1 |
| expiry date | date | 8 |
| broker ref | str | 14 |
| port of loading | str | 5 |

Owner: Finance team.

# Levant2Marine Voyage

The nightly batch picks up open levant2marine voyage records and carries them into the bordereau extract.
Finance reconciles the levant2marine voyage totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| voyage no | str | 12 |
| marine ref | str | 12 |
| rate pct | dec | 7 |
| reserve amount | dec | 15 |
| priority | int | 3 |
| net amount | dec | 15 |
| remarks | str | 120 |
| status code | code | 3 |
| contact email | str | 80 |
| gross weight kg | dec | 11 |
| cargo class | code | 4 |
| port of loading | str | 5 |

Owner: Operations team.

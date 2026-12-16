# Emea Liability Instalment

Finance reconciles the emea liability instalment totals against the ledger at the end of each period.
Every change to a emea liability instalment is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| liability ref | str | 16 |
| broker ref | str | 14 |
| peril code | code | 4 |
| updated ts | ts | 26 |
| cancelled flag | bool | 1 |
| country code | code | 2 |
| cargo class | code | 4 |
| deductible amount | dec | 15 |
| contact email | str | 80 |
| port of loading | str | 5 |

Owner: Operations team.

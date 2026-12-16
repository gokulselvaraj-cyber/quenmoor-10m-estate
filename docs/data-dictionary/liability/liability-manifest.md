# Liability Manifest

Finance reconciles the liability manifest totals against the ledger at the end of each period.
Every change to a liability manifest is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| liability ref | str | 12 |
| port of loading | str | 5 |
| priority | int | 3 |
| country code | code | 2 |
| vessel name | str | 40 |
| approved flag | bool | 1 |
| cargo class | code | 4 |
| peril code | code | 4 |
| deductible amount | dec | 15 |

Owner: Finance team.

# Baltic1Liability Manifest

The baltic1liability manifest is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a baltic1liability manifest is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| liability ref | str | 10 |
| priority | int | 3 |
| port of discharge | str | 5 |
| deductible amount | dec | 15 |
| settlement date | date | 8 |
| rate pct | dec | 7 |
| effective date | date | 8 |
| expiry date | date | 8 |
| approved flag | bool | 1 |
| net amount | dec | 15 |
| peril code | code | 4 |
| lien flag | bool | 1 |

Owner: Finance team.

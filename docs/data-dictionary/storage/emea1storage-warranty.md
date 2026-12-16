# Emea1Storage Warranty

Finance reconciles the emea1storage warranty totals against the ledger at the end of each period.
The nightly batch picks up open emea1storage warranty records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| warranty no | str | 12 |
| storage ref | str | 10 |
| cancelled flag | bool | 1 |
| status code | code | 3 |
| port of loading | str | 5 |
| priority | int | 3 |
| settlement date | date | 8 |
| sum insured | dec | 15 |
| line count | int | 5 |
| tax amount | dec | 13 |
| gross weight kg | dec | 11 |
| gross amount | dec | 15 |
| container count | int | 5 |

Owner: Operations team.

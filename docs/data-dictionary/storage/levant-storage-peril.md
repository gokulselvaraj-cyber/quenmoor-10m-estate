# Levant Storage Peril

Finance reconciles the levant storage peril totals against the ledger at the end of each period.
The nightly batch picks up open levant storage peril records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| storage ref | str | 12 |
| status code | code | 3 |
| lien flag | bool | 1 |
| peril code | code | 4 |
| sum insured | dec | 15 |
| gross amount | dec | 15 |
| reserve amount | dec | 15 |
| broker ref | str | 14 |
| settlement date | date | 8 |
| priority | int | 3 |
| remarks | str | 120 |
| currency code | code | 3 |

Owner: Operations team.

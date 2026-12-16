# Emea1Offshore Settlement

Finance reconciles the emea1offshore settlement totals against the ledger at the end of each period.
The nightly batch picks up open emea1offshore settlement records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| offshore ref | str | 16 |
| expiry date | date | 8 |
| settlement date | date | 8 |
| deductible amount | dec | 15 |
| voyage ref | str | 16 |
| gross weight kg | dec | 11 |
| contact email | str | 80 |
| sum insured | dec | 15 |
| line count | int | 5 |
| port of discharge | str | 5 |

Owner: Operations team.

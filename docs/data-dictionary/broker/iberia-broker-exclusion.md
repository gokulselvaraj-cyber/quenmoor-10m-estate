# Iberia Broker Exclusion

The nightly batch picks up open iberia broker exclusion records and carries them into the bordereau extract.
Finance reconciles the iberia broker exclusion totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| broker ref | str | 10 |
| peril code | code | 4 |
| voyage ref | str | 16 |
| status code | code | 3 |
| sum insured | dec | 15 |
| reserve amount | dec | 15 |
| currency code | code | 3 |
| remarks | str | 120 |
| surveyor ref | str | 12 |
| vessel name | str | 40 |
| gross weight kg | dec | 11 |
| gross amount | dec | 15 |
| line count | int | 5 |

Owner: Operations team.

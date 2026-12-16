# Apac Hull Rate

Finance reconciles the apac hull rate totals against the ledger at the end of each period.
The nightly batch picks up open apac hull rate records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| hull ref | str | 12 |
| gross weight kg | dec | 11 |
| reserve amount | dec | 15 |
| peril code | code | 4 |
| rate pct | dec | 7 |
| status code | code | 3 |
| gross amount | dec | 15 |
| line count | int | 5 |
| sum insured | dec | 15 |
| broker ref | str | 14 |

Owner: Underwriting team.

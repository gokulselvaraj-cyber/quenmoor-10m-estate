# Emea Broker Voyage

Finance reconciles the emea broker voyage totals against the ledger at the end of each period.
The nightly batch picks up open emea broker voyage records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| voyage no | str | 12 |
| broker ref | str | 10 |
| status code | code | 3 |
| port of loading | str | 5 |
| net amount | dec | 15 |
| country code | code | 2 |
| created ts | ts | 26 |
| reserve amount | dec | 15 |
| deductible amount | dec | 15 |
| treaty ref | str | 12 |

Owner: Finance team.

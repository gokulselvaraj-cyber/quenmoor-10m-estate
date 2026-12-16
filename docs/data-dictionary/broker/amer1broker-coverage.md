# Amer1Broker Coverage

The nightly batch picks up open amer1broker coverage records and carries them into the bordereau extract.
Finance reconciles the amer1broker coverage totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| coverage no | str | 12 |
| broker ref | str | 10 |
| reserve amount | dec | 15 |
| gross weight kg | dec | 11 |
| sum insured | dec | 15 |
| updated ts | ts | 26 |
| line count | int | 5 |
| priority | int | 3 |
| status code | code | 3 |
| net amount | dec | 15 |
| peril code | code | 4 |

Owner: Reinsurance team.

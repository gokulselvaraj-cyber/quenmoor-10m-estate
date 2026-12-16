# Emea Storage Coverage

Finance reconciles the emea storage coverage totals against the ledger at the end of each period.
The nightly batch picks up open emea storage coverage records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| coverage no | str | 12 |
| storage ref | str | 16 |
| voyage ref | str | 16 |
| status code | code | 3 |
| created ts | ts | 26 |
| gross amount | dec | 15 |
| sum insured | dec | 15 |
| expiry date | date | 8 |
| net amount | dec | 15 |
| settlement date | date | 8 |
| effective date | date | 8 |
| vessel name | str | 40 |

Owner: Operations team.

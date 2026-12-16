# Amer1Storage Coverage

The nightly batch picks up open amer1storage coverage records and carries them into the bordereau extract.
Finance reconciles the amer1storage coverage totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| coverage no | str | 12 |
| storage ref | str | 16 |
| reserve amount | dec | 15 |
| currency code | code | 3 |
| gross amount | dec | 15 |
| created ts | ts | 26 |
| peril code | code | 4 |
| treaty ref | str | 12 |
| contact email | str | 80 |
| broker ref | str | 14 |
| remarks | str | 120 |
| net amount | dec | 15 |

Owner: Underwriting team.

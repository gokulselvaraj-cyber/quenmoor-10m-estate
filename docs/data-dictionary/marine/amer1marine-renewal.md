# Amer1Marine Renewal

Finance reconciles the amer1marine renewal totals against the ledger at the end of each period.
The nightly batch picks up open amer1marine renewal records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| renewal no | str | 12 |
| marine ref | str | 12 |
| surveyor ref | str | 12 |
| tax amount | dec | 13 |
| sum insured | dec | 15 |
| line count | int | 5 |
| remarks | str | 120 |
| net amount | dec | 15 |
| currency code | code | 3 |
| gross weight kg | dec | 11 |
| treaty ref | str | 12 |

Owner: Operations team.

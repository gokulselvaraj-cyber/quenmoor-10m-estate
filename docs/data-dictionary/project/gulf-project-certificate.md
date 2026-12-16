# Gulf Project Certificate

Finance reconciles the gulf project certificate totals against the ledger at the end of each period.
The gulf project certificate is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| project ref | str | 12 |
| gross amount | dec | 15 |
| tax amount | dec | 13 |
| lien flag | bool | 1 |
| quantity | int | 9 |
| priority | int | 3 |
| remarks | str | 120 |
| sum insured | dec | 15 |
| reserve amount | dec | 15 |
| insured name | str | 60 |
| net amount | dec | 15 |

Owner: Underwriting team.

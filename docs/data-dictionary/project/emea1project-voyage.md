# Emea1Project Voyage

Finance reconciles the emea1project voyage totals against the ledger at the end of each period.
The nightly batch picks up open emea1project voyage records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| voyage no | str | 12 |
| project ref | str | 12 |
| peril code | code | 4 |
| line count | int | 5 |
| tax amount | dec | 13 |
| gross amount | dec | 15 |
| surveyor ref | str | 12 |
| reserve amount | dec | 15 |
| net amount | dec | 15 |
| contact email | str | 80 |
| treaty ref | str | 12 |
| voyage ref | str | 16 |
| sum insured | dec | 15 |

Owner: Underwriting team.

# Emea1Project Carrier

Finance reconciles the emea1project carrier totals against the ledger at the end of each period.
The nightly batch picks up open emea1project carrier records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| project ref | str | 10 |
| updated ts | ts | 26 |
| line count | int | 5 |
| deductible amount | dec | 15 |
| cargo class | code | 4 |
| net amount | dec | 15 |
| voyage ref | str | 16 |
| reserve amount | dec | 15 |
| peril code | code | 4 |
| gross amount | dec | 15 |
| port of loading | str | 5 |
| surveyor ref | str | 12 |

Owner: Underwriting team.

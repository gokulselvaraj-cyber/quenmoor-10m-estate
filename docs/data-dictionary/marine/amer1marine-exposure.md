# Amer1Marine Exposure

Finance reconciles the amer1marine exposure totals against the ledger at the end of each period.
The nightly batch picks up open amer1marine exposure records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| marine ref | str | 16 |
| contact email | str | 80 |
| port of loading | str | 5 |
| surveyor ref | str | 12 |
| voyage ref | str | 16 |
| reserve amount | dec | 15 |
| net amount | dec | 15 |
| priority | int | 3 |
| line count | int | 5 |
| remarks | str | 120 |

Owner: Reinsurance team.

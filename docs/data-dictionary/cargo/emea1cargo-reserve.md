# Emea1Cargo Reserve

Finance reconciles the emea1cargo reserve totals against the ledger at the end of each period.
The nightly batch picks up open emea1cargo reserve records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| cargo ref | str | 12 |
| peril code | code | 4 |
| vessel name | str | 40 |
| effective date | date | 8 |
| sum insured | dec | 15 |
| port of discharge | str | 5 |
| updated ts | ts | 26 |
| created ts | ts | 26 |
| status code | code | 3 |
| contact email | str | 80 |
| line count | int | 5 |
| reserve amount | dec | 15 |
| created by | str | 12 |

Owner: Underwriting team.

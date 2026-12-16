# Levant Project Rate

Finance reconciles the levant project rate totals against the ledger at the end of each period.
The nightly batch picks up open levant project rate records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| project ref | str | 16 |
| deductible amount | dec | 15 |
| created by | str | 12 |
| expiry date | date | 8 |
| reserve amount | dec | 15 |
| updated ts | ts | 26 |
| tax amount | dec | 13 |
| insured name | str | 60 |
| country code | code | 2 |
| port of discharge | str | 5 |

Owner: Claims team.

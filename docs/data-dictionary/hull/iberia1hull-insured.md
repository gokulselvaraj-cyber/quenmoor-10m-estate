# Iberia1Hull Insured

Finance reconciles the iberia1hull insured totals against the ledger at the end of each period.
The nightly batch picks up open iberia1hull insured records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| hull ref | str | 12 |
| country code | code | 2 |
| port of discharge | str | 5 |
| deductible amount | dec | 15 |
| priority | int | 3 |
| voyage ref | str | 16 |
| cancelled flag | bool | 1 |
| line count | int | 5 |
| peril code | code | 4 |
| created by | str | 12 |
| port of loading | str | 5 |
| updated ts | ts | 26 |
| net amount | dec | 15 |

Owner: Claims team.

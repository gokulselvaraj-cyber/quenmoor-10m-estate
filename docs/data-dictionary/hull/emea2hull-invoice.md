# Emea2Hull Invoice

The nightly batch picks up open emea2hull invoice records and carries them into the bordereau extract.
Finance reconciles the emea2hull invoice totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| hull ref | str | 10 |
| status code | code | 3 |
| port of loading | str | 5 |
| deductible amount | dec | 15 |
| insured name | str | 60 |
| line count | int | 5 |
| effective date | date | 8 |
| net amount | dec | 15 |
| surveyor ref | str | 12 |
| vessel name | str | 40 |
| container count | int | 5 |
| updated ts | ts | 26 |

Owner: Claims team.

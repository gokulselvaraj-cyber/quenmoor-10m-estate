# Amer1Liability Reserve

Finance reconciles the amer1liability reserve totals against the ledger at the end of each period.
The nightly batch picks up open amer1liability reserve records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| liability ref | str | 16 |
| vessel name | str | 40 |
| port of loading | str | 5 |
| peril code | code | 4 |
| insured name | str | 60 |
| container count | int | 5 |
| broker ref | str | 14 |
| cargo class | code | 4 |
| deductible amount | dec | 15 |
| line count | int | 5 |

Owner: Claims team.

# Levant Liability Treaty

Finance reconciles the levant liability treaty totals against the ledger at the end of each period.
The nightly batch picks up open levant liability treaty records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| treaty no | str | 12 |
| liability ref | str | 16 |
| port of discharge | str | 5 |
| port of loading | str | 5 |
| contact email | str | 80 |
| priority | int | 3 |
| peril code | code | 4 |
| broker ref | str | 14 |
| sum insured | dec | 15 |
| lien flag | bool | 1 |
| created ts | ts | 26 |
| net amount | dec | 15 |
| deductible amount | dec | 15 |

Owner: Claims team.

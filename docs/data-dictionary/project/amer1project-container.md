# Amer1Project Container

Underwriting authority limits apply to the amer1project container; amounts above the limit go to a referral queue.
Finance reconciles the amer1project container totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| project ref | str | 12 |
| surveyor ref | str | 12 |
| reserve amount | dec | 15 |
| deductible amount | dec | 15 |
| sum insured | dec | 15 |
| approved flag | bool | 1 |
| line count | int | 5 |
| port of discharge | str | 5 |
| lien flag | bool | 1 |
| updated ts | ts | 26 |
| broker ref | str | 14 |
| cargo class | code | 4 |
| cancelled flag | bool | 1 |

Owner: Underwriting team.

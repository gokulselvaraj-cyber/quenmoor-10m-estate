# Emea Fleet Clause

Finance reconciles the emea fleet clause totals against the ledger at the end of each period.
Underwriting authority limits apply to the emea fleet clause; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| fleet ref | str | 10 |
| lien flag | bool | 1 |
| sum insured | dec | 15 |
| treaty ref | str | 12 |
| reserve amount | dec | 15 |
| effective date | date | 8 |
| voyage ref | str | 16 |
| port of loading | str | 5 |
| gross amount | dec | 15 |
| updated ts | ts | 26 |

Owner: Underwriting team.

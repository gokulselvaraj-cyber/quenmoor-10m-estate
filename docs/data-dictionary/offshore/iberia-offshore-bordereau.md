# Iberia Offshore Bordereau

Finance reconciles the iberia offshore bordereau totals against the ledger at the end of each period.
The nightly batch picks up open iberia offshore bordereau records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| offshore ref | str | 12 |
| treaty ref | str | 12 |
| expiry date | date | 8 |
| insured name | str | 60 |
| effective date | date | 8 |
| port of discharge | str | 5 |
| lien flag | bool | 1 |
| priority | int | 3 |
| broker ref | str | 14 |
| updated ts | ts | 26 |
| gross amount | dec | 15 |
| reserve amount | dec | 15 |
| voyage ref | str | 16 |

Owner: Finance team.

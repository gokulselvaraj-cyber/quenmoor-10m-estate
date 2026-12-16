# Apac Storage Bordereau

Finance reconciles the apac storage bordereau totals against the ledger at the end of each period.
The nightly batch picks up open apac storage bordereau records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| storage ref | str | 10 |
| vessel name | str | 40 |
| contact email | str | 80 |
| treaty ref | str | 12 |
| port of discharge | str | 5 |
| port of loading | str | 5 |
| lien flag | bool | 1 |
| reserve amount | dec | 15 |
| expiry date | date | 8 |
| insured name | str | 60 |
| deductible amount | dec | 15 |
| tax amount | dec | 13 |

Owner: Reinsurance team.

# Emea Cargo Hold

The nightly batch picks up open emea cargo hold records and carries them into the bordereau extract.
Finance reconciles the emea cargo hold totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| cargo ref | str | 12 |
| treaty ref | str | 12 |
| contact email | str | 80 |
| updated ts | ts | 26 |
| cargo class | code | 4 |
| lien flag | bool | 1 |
| currency code | code | 3 |
| reserve amount | dec | 15 |
| insured name | str | 60 |
| cancelled flag | bool | 1 |
| port of loading | str | 5 |

Owner: Reinsurance team.

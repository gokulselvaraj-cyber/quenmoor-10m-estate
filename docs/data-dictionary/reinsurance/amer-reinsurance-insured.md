# Amer Reinsurance Insured

The nightly batch picks up open amer reinsurance insured records and carries them into the bordereau extract.
Finance reconciles the amer reinsurance insured totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| reinsurance ref | str | 12 |
| surveyor ref | str | 12 |
| cargo class | code | 4 |
| lien flag | bool | 1 |
| port of loading | str | 5 |
| updated ts | ts | 26 |
| settlement date | date | 8 |
| net amount | dec | 15 |

Owner: Underwriting team.

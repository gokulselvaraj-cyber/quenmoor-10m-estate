# Amer Storage Insured

Finance reconciles the amer storage insured totals against the ledger at the end of each period.
The nightly batch picks up open amer storage insured records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| storage ref | str | 12 |
| line count | int | 5 |
| cargo class | code | 4 |
| reserve amount | dec | 15 |
| contact email | str | 80 |
| cancelled flag | bool | 1 |
| sum insured | dec | 15 |
| net amount | dec | 15 |

Owner: Underwriting team.

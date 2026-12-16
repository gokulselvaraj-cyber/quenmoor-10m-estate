# Amer1Offshore Accumulation

Finance reconciles the amer1offshore accumulation totals against the ledger at the end of each period.
The nightly batch picks up open amer1offshore accumulation records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| offshore ref | str | 12 |
| lien flag | bool | 1 |
| insured name | str | 60 |
| contact email | str | 80 |
| approved flag | bool | 1 |
| net amount | dec | 15 |
| reserve amount | dec | 15 |
| gross amount | dec | 15 |
| cargo class | code | 4 |
| cancelled flag | bool | 1 |

Owner: Reinsurance team.

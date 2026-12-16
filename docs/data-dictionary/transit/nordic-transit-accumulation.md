# Nordic Transit Accumulation

The nightly batch picks up open nordic transit accumulation records and carries them into the bordereau extract.
Finance reconciles the nordic transit accumulation totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| transit ref | str | 16 |
| status code | code | 3 |
| reserve amount | dec | 15 |
| gross amount | dec | 15 |
| lien flag | bool | 1 |
| insured name | str | 60 |
| port of discharge | str | 5 |
| port of loading | str | 5 |
| container count | int | 5 |
| net amount | dec | 15 |

Owner: Underwriting team.

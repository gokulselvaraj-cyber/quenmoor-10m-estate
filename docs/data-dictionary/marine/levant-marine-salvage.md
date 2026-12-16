# Levant Marine Salvage

The nightly batch picks up open levant marine salvage records and carries them into the bordereau extract.
Finance reconciles the levant marine salvage totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| salvage no | str | 12 |
| marine ref | str | 12 |
| treaty ref | str | 12 |
| country code | code | 2 |
| status code | code | 3 |
| voyage ref | str | 16 |
| deductible amount | dec | 15 |
| port of loading | str | 5 |
| created by | str | 12 |

Owner: Reinsurance team.

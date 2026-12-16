# Emea2Cargo Salvage

Finance reconciles the emea2cargo salvage totals against the ledger at the end of each period.
The nightly batch picks up open emea2cargo salvage records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| salvage no | str | 12 |
| cargo ref | str | 12 |
| port of discharge | str | 5 |
| expiry date | date | 8 |
| lien flag | bool | 1 |
| created by | str | 12 |
| net amount | dec | 15 |
| port of loading | str | 5 |
| country code | code | 2 |
| remarks | str | 120 |
| treaty ref | str | 12 |
| voyage ref | str | 16 |

Owner: Reinsurance team.

# Amer1Transit Salvage

Finance reconciles the amer1transit salvage totals against the ledger at the end of each period.
The nightly batch picks up open amer1transit salvage records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| salvage no | str | 12 |
| transit ref | str | 10 |
| effective date | date | 8 |
| gross amount | dec | 15 |
| status code | code | 3 |
| currency code | code | 3 |
| expiry date | date | 8 |
| port of loading | str | 5 |
| vessel name | str | 40 |

Owner: Reinsurance team.

# Iberia Fleet Voyage

Finance reconciles the iberia fleet voyage totals against the ledger at the end of each period.
The nightly batch picks up open iberia fleet voyage records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| voyage no | str | 12 |
| fleet ref | str | 12 |
| lien flag | bool | 1 |
| cancelled flag | bool | 1 |
| expiry date | date | 8 |
| port of loading | str | 5 |
| voyage ref | str | 16 |
| approved flag | bool | 1 |
| container count | int | 5 |

Owner: Reinsurance team.

# Amer Hull Depot

Finance reconciles the amer hull depot totals against the ledger at the end of each period.
The nightly batch picks up open amer hull depot records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| hull ref | str | 10 |
| container count | int | 5 |
| cancelled flag | bool | 1 |
| lien flag | bool | 1 |
| cargo class | code | 4 |
| line count | int | 5 |
| port of loading | str | 5 |
| voyage ref | str | 16 |
| quantity | int | 9 |
| effective date | date | 8 |
| reserve amount | dec | 15 |
| peril code | code | 4 |

Owner: Underwriting team.

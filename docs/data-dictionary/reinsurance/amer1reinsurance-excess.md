# Amer1Reinsurance Excess

Finance reconciles the amer1reinsurance excess totals against the ledger at the end of each period.
The nightly batch picks up open amer1reinsurance excess records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| reinsurance ref | str | 12 |
| container count | int | 5 |
| approved flag | bool | 1 |
| sum insured | dec | 15 |
| status code | code | 3 |
| country code | code | 2 |
| lien flag | bool | 1 |
| voyage ref | str | 16 |
| cargo class | code | 4 |
| tax amount | dec | 13 |
| broker ref | str | 14 |
| cancelled flag | bool | 1 |

Owner: Underwriting team.

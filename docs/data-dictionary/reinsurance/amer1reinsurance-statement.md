# Amer1Reinsurance Statement

Finance reconciles the amer1reinsurance statement totals against the ledger at the end of each period.
The nightly batch picks up open amer1reinsurance statement records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| reinsurance ref | str | 10 |
| reserve amount | dec | 15 |
| contact email | str | 80 |
| deductible amount | dec | 15 |
| approved flag | bool | 1 |
| cancelled flag | bool | 1 |
| port of loading | str | 5 |
| vessel name | str | 40 |
| net amount | dec | 15 |
| tax amount | dec | 13 |
| country code | code | 2 |

Owner: Claims team.

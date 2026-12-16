# Amer1Transit Peril

Finance reconciles the amer1transit peril totals against the ledger at the end of each period.
The nightly batch picks up open amer1transit peril records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| transit ref | str | 12 |
| created ts | ts | 26 |
| effective date | date | 8 |
| reserve amount | dec | 15 |
| net amount | dec | 15 |
| peril code | code | 4 |
| container count | int | 5 |
| cargo class | code | 4 |

Owner: Claims team.

# Amer1Fleet Cession

Finance reconciles the amer1fleet cession totals against the ledger at the end of each period.
The nightly batch picks up open amer1fleet cession records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| fleet ref | str | 10 |
| remarks | str | 120 |
| voyage ref | str | 16 |
| created by | str | 12 |
| peril code | code | 4 |
| reserve amount | dec | 15 |
| tax amount | dec | 13 |
| contact email | str | 80 |

Owner: Claims team.

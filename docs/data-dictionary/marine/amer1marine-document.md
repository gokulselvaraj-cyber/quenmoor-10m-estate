# Amer1Marine Document

Finance reconciles the amer1marine document totals against the ledger at the end of each period.
The nightly batch picks up open amer1marine document records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| marine ref | str | 16 |
| surveyor ref | str | 12 |
| approved flag | bool | 1 |
| remarks | str | 120 |
| cargo class | code | 4 |
| lien flag | bool | 1 |
| created ts | ts | 26 |
| settlement date | date | 8 |
| status code | code | 3 |
| rate pct | dec | 7 |
| peril code | code | 4 |
| port of loading | str | 5 |

Owner: Claims team.

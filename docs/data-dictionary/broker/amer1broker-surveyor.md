# Amer1Broker Surveyor

Finance reconciles the amer1broker surveyor totals against the ledger at the end of each period.
The nightly batch picks up open amer1broker surveyor records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| surveyor no | str | 12 |
| broker ref | str | 10 |
| created by | str | 12 |
| cargo class | code | 4 |
| line count | int | 5 |
| gross amount | dec | 15 |
| reserve amount | dec | 15 |
| updated ts | ts | 26 |
| container count | int | 5 |
| lien flag | bool | 1 |
| approved flag | bool | 1 |
| port of loading | str | 5 |

Owner: Reinsurance team.

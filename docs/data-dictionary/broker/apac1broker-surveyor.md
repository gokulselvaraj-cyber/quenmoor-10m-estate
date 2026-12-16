# Apac1Broker Surveyor

Finance reconciles the apac1broker surveyor totals against the ledger at the end of each period.
The nightly batch picks up open apac1broker surveyor records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| surveyor no | str | 12 |
| broker ref | str | 12 |
| port of discharge | str | 5 |
| currency code | code | 3 |
| lien flag | bool | 1 |
| settlement date | date | 8 |
| voyage ref | str | 16 |
| reserve amount | dec | 15 |
| net amount | dec | 15 |
| surveyor ref | str | 12 |
| effective date | date | 8 |
| country code | code | 2 |
| updated ts | ts | 26 |

Owner: Operations team.

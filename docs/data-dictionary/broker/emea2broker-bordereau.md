# Emea2Broker Bordereau

Finance reconciles the emea2broker bordereau totals against the ledger at the end of each period.
The nightly batch picks up open emea2broker bordereau records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| broker ref | str | 12 |
| lien flag | bool | 1 |
| quantity | int | 9 |
| contact email | str | 80 |
| created by | str | 12 |
| status code | code | 3 |
| expiry date | date | 8 |
| net amount | dec | 15 |
| country code | code | 2 |
| voyage ref | str | 16 |
| deductible amount | dec | 15 |
| port of loading | str | 5 |
| peril code | code | 4 |

Owner: Finance team.

# Emea Cargo Journal

The nightly batch picks up open emea cargo journal records and carries them into the bordereau extract.
Finance reconciles the emea cargo journal totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| cargo ref | str | 10 |
| reserve amount | dec | 15 |
| priority | int | 3 |
| lien flag | bool | 1 |
| expiry date | date | 8 |
| approved flag | bool | 1 |
| status code | code | 3 |
| remarks | str | 120 |
| peril code | code | 4 |
| port of loading | str | 5 |
| port of discharge | str | 5 |

Owner: Finance team.

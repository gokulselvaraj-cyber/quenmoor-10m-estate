# Amer Project Peril

The nightly batch picks up open amer project peril records and carries them into the bordereau extract.
Finance reconciles the amer project peril totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| project ref | str | 10 |
| gross amount | dec | 15 |
| currency code | code | 3 |
| contact email | str | 80 |
| updated ts | ts | 26 |
| rate pct | dec | 7 |
| lien flag | bool | 1 |
| priority | int | 3 |
| remarks | str | 120 |
| port of loading | str | 5 |

Owner: Underwriting team.

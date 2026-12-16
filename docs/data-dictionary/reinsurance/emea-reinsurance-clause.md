# Emea Reinsurance Clause

The nightly batch picks up open emea reinsurance clause records and carries them into the bordereau extract.
Finance reconciles the emea reinsurance clause totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| reinsurance ref | str | 16 |
| gross amount | dec | 15 |
| remarks | str | 120 |
| peril code | code | 4 |
| settlement date | date | 8 |
| port of loading | str | 5 |
| rate pct | dec | 7 |
| treaty ref | str | 12 |
| vessel name | str | 40 |
| lien flag | bool | 1 |

Owner: Claims team.

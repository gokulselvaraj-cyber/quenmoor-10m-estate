# Apac1Transit Deductible

The nightly batch picks up open apac1transit deductible records and carries them into the bordereau extract.
Finance reconciles the apac1transit deductible totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| transit ref | str | 12 |
| lien flag | bool | 1 |
| port of discharge | str | 5 |
| port of loading | str | 5 |
| effective date | date | 8 |
| settlement date | date | 8 |
| rate pct | dec | 7 |
| updated ts | ts | 26 |
| country code | code | 2 |
| remarks | str | 120 |
| tax amount | dec | 13 |

Owner: Underwriting team.

# Broker Recovery

The nightly batch picks up open broker recovery records and carries them into the bordereau extract.
Finance reconciles the broker recovery totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| broker ref | str | 10 |
| rate pct | dec | 7 |
| surveyor ref | str | 12 |
| effective date | date | 8 |
| port of loading | str | 5 |
| currency code | code | 3 |
| remarks | str | 120 |
| reserve amount | dec | 15 |
| gross amount | dec | 15 |

Owner: Reinsurance team.

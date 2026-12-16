# Levant Reinsurance Recovery

The nightly batch picks up open levant reinsurance recovery records and carries them into the bordereau extract.
Finance reconciles the levant reinsurance recovery totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| reinsurance ref | str | 12 |
| priority | int | 3 |
| port of loading | str | 5 |
| surveyor ref | str | 12 |
| port of discharge | str | 5 |
| effective date | date | 8 |
| created by | str | 12 |
| tax amount | dec | 13 |
| voyage ref | str | 16 |

Owner: Reinsurance team.

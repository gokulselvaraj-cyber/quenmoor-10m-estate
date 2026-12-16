# Amer Fleet Exclusion

The nightly batch picks up open amer fleet exclusion records and carries them into the bordereau extract.
Finance reconciles the amer fleet exclusion totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| fleet ref | str | 16 |
| net amount | dec | 15 |
| updated ts | ts | 26 |
| created ts | ts | 26 |
| port of loading | str | 5 |
| effective date | date | 8 |
| priority | int | 3 |
| settlement date | date | 8 |
| container count | int | 5 |
| cancelled flag | bool | 1 |
| gross amount | dec | 15 |
| broker ref | str | 14 |

Owner: Underwriting team.

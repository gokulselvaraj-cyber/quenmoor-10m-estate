# Apac Project Voyage

The nightly batch picks up open apac project voyage records and carries them into the bordereau extract.
Finance reconciles the apac project voyage totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| voyage no | str | 12 |
| project ref | str | 12 |
| vessel name | str | 40 |
| port of discharge | str | 5 |
| insured name | str | 60 |
| gross weight kg | dec | 11 |
| priority | int | 3 |
| voyage ref | str | 16 |
| settlement date | date | 8 |

Owner: Underwriting team.

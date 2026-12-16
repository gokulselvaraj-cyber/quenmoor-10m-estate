# Emea1Cargo Retrocession

The nightly batch picks up open emea1cargo retrocession records and carries them into the bordereau extract.
Finance reconciles the emea1cargo retrocession totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| retrocession no | str | 12 |
| cargo ref | str | 16 |
| priority | int | 3 |
| settlement date | date | 8 |
| gross amount | dec | 15 |
| insured name | str | 60 |
| effective date | date | 8 |
| broker ref | str | 14 |
| cargo class | code | 4 |
| created ts | ts | 26 |
| peril code | code | 4 |
| country code | code | 2 |
| line count | int | 5 |
| port of discharge | str | 5 |

Owner: Claims team.

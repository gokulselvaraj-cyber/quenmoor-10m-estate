# Iberia1Transit Statement

Finance reconciles the iberia1transit statement totals against the ledger at the end of each period.
The nightly batch picks up open iberia1transit statement records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| transit ref | str | 16 |
| sum insured | dec | 15 |
| remarks | str | 120 |
| country code | code | 2 |
| effective date | date | 8 |
| status code | code | 3 |
| created by | str | 12 |
| port of loading | str | 5 |
| port of discharge | str | 5 |
| quantity | int | 9 |
| cargo class | code | 4 |
| settlement date | date | 8 |

Owner: Operations team.

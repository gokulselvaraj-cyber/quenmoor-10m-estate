# Apac1Transit Route

The nightly batch picks up open apac1transit route records and carries them into the bordereau extract.
Finance reconciles the apac1transit route totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| transit ref | str | 16 |
| peril code | code | 4 |
| line count | int | 5 |
| sum insured | dec | 15 |
| updated ts | ts | 26 |
| remarks | str | 120 |
| net amount | dec | 15 |
| port of loading | str | 5 |
| container count | int | 5 |
| priority | int | 3 |
| vessel name | str | 40 |

Owner: Reinsurance team.

# Emea Cargo Slip

The nightly batch picks up open emea cargo slip records and carries them into the bordereau extract.
Finance reconciles the emea cargo slip totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| cargo ref | str | 12 |
| quantity | int | 9 |
| cargo class | code | 4 |
| priority | int | 3 |
| port of loading | str | 5 |
| vessel name | str | 40 |
| sum insured | dec | 15 |
| effective date | date | 8 |
| gross weight kg | dec | 11 |

Owner: Finance team.

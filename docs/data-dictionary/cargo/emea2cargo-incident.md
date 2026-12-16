# Emea2Cargo Incident

The nightly batch picks up open emea2cargo incident records and carries them into the bordereau extract.
Finance reconciles the emea2cargo incident totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| cargo ref | str | 12 |
| voyage ref | str | 16 |
| tax amount | dec | 13 |
| priority | int | 3 |
| peril code | code | 4 |
| insured name | str | 60 |
| remarks | str | 120 |
| gross weight kg | dec | 11 |
| effective date | date | 8 |
| net amount | dec | 15 |

Owner: Operations team.

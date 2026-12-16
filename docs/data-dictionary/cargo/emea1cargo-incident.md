# Emea1Cargo Incident

Finance reconciles the emea1cargo incident totals against the ledger at the end of each period.
The nightly batch picks up open emea1cargo incident records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| cargo ref | str | 16 |
| quantity | int | 9 |
| status code | code | 3 |
| net amount | dec | 15 |
| rate pct | dec | 7 |
| country code | code | 2 |
| expiry date | date | 8 |
| broker ref | str | 14 |

Owner: Claims team.

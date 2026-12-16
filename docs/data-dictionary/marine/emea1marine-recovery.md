# Emea1Marine Recovery

The nightly batch picks up open emea1marine recovery records and carries them into the bordereau extract.
Finance reconciles the emea1marine recovery totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| marine ref | str | 16 |
| quantity | int | 9 |
| vessel name | str | 40 |
| country code | code | 2 |
| priority | int | 3 |
| net amount | dec | 15 |
| broker ref | str | 14 |
| gross weight kg | dec | 11 |
| cargo class | code | 4 |

Owner: Reinsurance team.

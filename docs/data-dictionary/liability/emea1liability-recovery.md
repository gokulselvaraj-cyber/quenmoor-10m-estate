# Emea1Liability Recovery

The nightly batch picks up open emea1liability recovery records and carries them into the bordereau extract.
Every change to a emea1liability recovery is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| liability ref | str | 12 |
| priority | int | 3 |
| net amount | dec | 15 |
| cargo class | code | 4 |
| gross weight kg | dec | 11 |
| voyage ref | str | 16 |
| broker ref | str | 14 |
| treaty ref | str | 12 |
| reserve amount | dec | 15 |
| vessel name | str | 40 |
| line count | int | 5 |
| deductible amount | dec | 15 |

Owner: Reinsurance team.

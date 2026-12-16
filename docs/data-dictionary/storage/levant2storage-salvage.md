# Levant2Storage Salvage

Every change to a levant2storage salvage is written to the audit table with the user id and a timestamp.
The nightly batch picks up open levant2storage salvage records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| salvage no | str | 12 |
| storage ref | str | 10 |
| approved flag | bool | 1 |
| cargo class | code | 4 |
| reserve amount | dec | 15 |
| settlement date | date | 8 |
| rate pct | dec | 7 |
| vessel name | str | 40 |
| insured name | str | 60 |
| currency code | code | 3 |
| priority | int | 3 |
| surveyor ref | str | 12 |
| voyage ref | str | 16 |

Owner: Reinsurance team.

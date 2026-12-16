# Emea2Storage Endorsement

The nightly batch picks up open emea2storage endorsement records and carries them into the bordereau extract.
Finance reconciles the emea2storage endorsement totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| endorsement no | str | 12 |
| storage ref | str | 10 |
| gross weight kg | dec | 11 |
| insured name | str | 60 |
| voyage ref | str | 16 |
| settlement date | date | 8 |
| reserve amount | dec | 15 |
| vessel name | str | 40 |
| created by | str | 12 |
| surveyor ref | str | 12 |
| remarks | str | 120 |
| approved flag | bool | 1 |
| cancelled flag | bool | 1 |
| priority | int | 3 |

Owner: Finance team.

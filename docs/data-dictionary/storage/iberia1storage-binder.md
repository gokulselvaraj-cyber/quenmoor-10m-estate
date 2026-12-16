# Iberia1Storage Binder

Underwriting authority limits apply to the iberia1storage binder; amounts above the limit go to a referral queue.
The nightly batch picks up open iberia1storage binder records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| binder no | str | 12 |
| storage ref | str | 10 |
| settlement date | date | 8 |
| remarks | str | 120 |
| voyage ref | str | 16 |
| cargo class | code | 4 |
| gross weight kg | dec | 11 |
| broker ref | str | 14 |
| peril code | code | 4 |

Owner: Finance team.

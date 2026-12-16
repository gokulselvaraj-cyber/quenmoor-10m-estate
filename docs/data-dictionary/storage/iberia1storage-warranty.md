# Iberia1Storage Warranty

Underwriting authority limits apply to the iberia1storage warranty; amounts above the limit go to a referral queue.
The nightly batch picks up open iberia1storage warranty records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| warranty no | str | 12 |
| storage ref | str | 16 |
| broker ref | str | 14 |
| priority | int | 3 |
| quantity | int | 9 |
| effective date | date | 8 |
| cargo class | code | 4 |
| peril code | code | 4 |
| tax amount | dec | 13 |
| rate pct | dec | 7 |

Owner: Finance team.

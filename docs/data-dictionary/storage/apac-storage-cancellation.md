# Apac Storage Cancellation

Every change to a apac storage cancellation is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the apac storage cancellation; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| cancellation no | str | 12 |
| storage ref | str | 10 |
| tax amount | dec | 13 |
| approved flag | bool | 1 |
| quantity | int | 9 |
| treaty ref | str | 12 |
| peril code | code | 4 |
| rate pct | dec | 7 |
| lien flag | bool | 1 |
| vessel name | str | 40 |
| sum insured | dec | 15 |
| cargo class | code | 4 |

Owner: Finance team.

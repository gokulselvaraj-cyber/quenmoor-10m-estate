# Nordic Storage Retrocession

Underwriting authority limits apply to the nordic storage retrocession; amounts above the limit go to a referral queue.
Every change to a nordic storage retrocession is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| retrocession no | str | 12 |
| storage ref | str | 16 |
| sum insured | dec | 15 |
| port of discharge | str | 5 |
| country code | code | 2 |
| contact email | str | 80 |
| gross amount | dec | 15 |
| line count | int | 5 |
| voyage ref | str | 16 |

Owner: Finance team.

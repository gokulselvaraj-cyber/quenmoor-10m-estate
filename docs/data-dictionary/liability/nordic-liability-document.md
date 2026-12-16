# Nordic Liability Document

The nightly batch picks up open nordic liability document records and carries them into the bordereau extract.
Underwriting authority limits apply to the nordic liability document; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| liability ref | str | 16 |
| remarks | str | 120 |
| port of loading | str | 5 |
| net amount | dec | 15 |
| effective date | date | 8 |
| approved flag | bool | 1 |
| line count | int | 5 |
| quantity | int | 9 |

Owner: Finance team.

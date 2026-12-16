# Nordic Hull Retrocession

Underwriting authority limits apply to the nordic hull retrocession; amounts above the limit go to a referral queue.
Every change to a nordic hull retrocession is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| retrocession no | str | 12 |
| hull ref | str | 16 |
| peril code | code | 4 |
| line count | int | 5 |
| settlement date | date | 8 |
| cargo class | code | 4 |
| lien flag | bool | 1 |
| status code | code | 3 |
| gross weight kg | dec | 11 |
| container count | int | 5 |
| approved flag | bool | 1 |

Owner: Reinsurance team.

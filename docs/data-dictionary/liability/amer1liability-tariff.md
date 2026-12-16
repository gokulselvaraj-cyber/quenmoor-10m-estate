# Amer1Liability Tariff

Every change to a amer1liability tariff is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the amer1liability tariff; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| liability ref | str | 16 |
| cargo class | code | 4 |
| peril code | code | 4 |
| approved flag | bool | 1 |
| cancelled flag | bool | 1 |
| effective date | date | 8 |
| quantity | int | 9 |
| vessel name | str | 40 |
| rate pct | dec | 7 |
| surveyor ref | str | 12 |
| deductible amount | dec | 15 |
| status code | code | 3 |
| currency code | code | 3 |

Owner: Claims team.

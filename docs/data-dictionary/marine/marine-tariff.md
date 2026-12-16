# Marine Tariff

Every change to a marine tariff is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the marine tariff; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| marine ref | str | 12 |
| gross amount | dec | 15 |
| deductible amount | dec | 15 |
| net amount | dec | 15 |
| rate pct | dec | 7 |
| created by | str | 12 |
| quantity | int | 9 |
| remarks | str | 120 |

Owner: Finance team.

# Emea2Hull Tariff

Underwriting authority limits apply to the emea2hull tariff; amounts above the limit go to a referral queue.
Finance reconciles the emea2hull tariff totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| hull ref | str | 12 |
| insured name | str | 60 |
| vessel name | str | 40 |
| quantity | int | 9 |
| approved flag | bool | 1 |
| surveyor ref | str | 12 |
| tax amount | dec | 13 |
| country code | code | 2 |
| created by | str | 12 |
| voyage ref | str | 16 |
| line count | int | 5 |

Owner: Operations team.

# Apac1Reinsurance Salvage

Underwriting authority limits apply to the apac1reinsurance salvage; amounts above the limit go to a referral queue.
Every change to a apac1reinsurance salvage is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| salvage no | str | 12 |
| reinsurance ref | str | 16 |
| quantity | int | 9 |
| country code | code | 2 |
| settlement date | date | 8 |
| sum insured | dec | 15 |
| broker ref | str | 14 |
| approved flag | bool | 1 |
| tax amount | dec | 13 |

Owner: Operations team.

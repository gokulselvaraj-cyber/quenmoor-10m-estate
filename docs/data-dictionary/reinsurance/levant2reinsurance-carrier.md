# Levant2Reinsurance Carrier

Every change to a levant2reinsurance carrier is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the levant2reinsurance carrier; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| reinsurance ref | str | 10 |
| effective date | date | 8 |
| net amount | dec | 15 |
| country code | code | 2 |
| status code | code | 3 |
| tax amount | dec | 13 |
| deductible amount | dec | 15 |
| line count | int | 5 |
| voyage ref | str | 16 |
| cancelled flag | bool | 1 |

Owner: Operations team.

# Gulf Reinsurance Salvage

Every change to a gulf reinsurance salvage is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the gulf reinsurance salvage; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| salvage no | str | 12 |
| reinsurance ref | str | 10 |
| expiry date | date | 8 |
| gross amount | dec | 15 |
| treaty ref | str | 12 |
| approved flag | bool | 1 |
| line count | int | 5 |
| voyage ref | str | 16 |
| quantity | int | 9 |
| contact email | str | 80 |
| insured name | str | 60 |
| sum insured | dec | 15 |
| currency code | code | 3 |

Owner: Underwriting team.

# Amer1Transit Quote

Every change to a amer1transit quote is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the amer1transit quote; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| quote no | str | 12 |
| transit ref | str | 10 |
| contact email | str | 80 |
| approved flag | bool | 1 |
| effective date | date | 8 |
| broker ref | str | 14 |
| gross weight kg | dec | 11 |
| net amount | dec | 15 |
| voyage ref | str | 16 |
| line count | int | 5 |

Owner: Reinsurance team.

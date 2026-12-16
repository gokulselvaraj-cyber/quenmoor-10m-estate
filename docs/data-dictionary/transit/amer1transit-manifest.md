# Amer1Transit Manifest

Every change to a amer1transit manifest is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the amer1transit manifest; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| transit ref | str | 10 |
| approved flag | bool | 1 |
| priority | int | 3 |
| line count | int | 5 |
| deductible amount | dec | 15 |
| remarks | str | 120 |
| net amount | dec | 15 |
| gross amount | dec | 15 |
| contact email | str | 80 |
| created by | str | 12 |

Owner: Underwriting team.

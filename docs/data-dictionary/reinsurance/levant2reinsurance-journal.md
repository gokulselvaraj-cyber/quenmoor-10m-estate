# Levant2Reinsurance Journal

Every change to a levant2reinsurance journal is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the levant2reinsurance journal; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| reinsurance ref | str | 10 |
| port of discharge | str | 5 |
| treaty ref | str | 12 |
| gross weight kg | dec | 11 |
| deductible amount | dec | 15 |
| net amount | dec | 15 |
| line count | int | 5 |
| approved flag | bool | 1 |

Owner: Finance team.

# Emea1Broker Payment

Every change to a emea1broker payment is written to the audit table with the user id and a timestamp.
Every change to a emea1broker payment is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| broker ref | str | 16 |
| priority | int | 3 |
| remarks | str | 120 |
| created by | str | 12 |
| gross amount | dec | 15 |
| deductible amount | dec | 15 |
| insured name | str | 60 |
| gross weight kg | dec | 11 |
| line count | int | 5 |
| lien flag | bool | 1 |
| net amount | dec | 15 |

Owner: Operations team.

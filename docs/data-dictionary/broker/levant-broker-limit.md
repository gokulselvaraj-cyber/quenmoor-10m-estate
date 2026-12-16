# Levant Broker Limit

Every change to a levant broker limit is written to the audit table with the user id and a timestamp.
Every change to a levant broker limit is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| broker ref | str | 16 |
| quantity | int | 9 |
| remarks | str | 120 |
| port of discharge | str | 5 |
| expiry date | date | 8 |
| tax amount | dec | 13 |
| created ts | ts | 26 |
| deductible amount | dec | 15 |
| line count | int | 5 |
| effective date | date | 8 |
| sum insured | dec | 15 |

Owner: Reinsurance team.

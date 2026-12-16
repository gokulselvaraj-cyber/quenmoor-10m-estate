# Levant Broker Voyage

Every change to a levant broker voyage is written to the audit table with the user id and a timestamp.
Every change to a levant broker voyage is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| voyage no | str | 12 |
| broker ref | str | 10 |
| gross weight kg | dec | 11 |
| tax amount | dec | 13 |
| quantity | int | 9 |
| currency code | code | 3 |
| treaty ref | str | 12 |
| remarks | str | 120 |
| surveyor ref | str | 12 |
| peril code | code | 4 |
| gross amount | dec | 15 |
| created by | str | 12 |

Owner: Underwriting team.

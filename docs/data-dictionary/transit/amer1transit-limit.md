# Amer1Transit Limit

Every change to a amer1transit limit is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the amer1transit limit; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| transit ref | str | 16 |
| voyage ref | str | 16 |
| remarks | str | 120 |
| created ts | ts | 26 |
| currency code | code | 3 |
| cancelled flag | bool | 1 |
| quantity | int | 9 |
| treaty ref | str | 12 |
| effective date | date | 8 |
| gross amount | dec | 15 |

Owner: Underwriting team.

# Amer1Transit Depot

Underwriting authority limits apply to the amer1transit depot; amounts above the limit go to a referral queue.
Every change to a amer1transit depot is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| transit ref | str | 16 |
| cargo class | code | 4 |
| treaty ref | str | 12 |
| peril code | code | 4 |
| tax amount | dec | 13 |
| vessel name | str | 40 |
| status code | code | 3 |
| remarks | str | 120 |
| cancelled flag | bool | 1 |
| gross weight kg | dec | 11 |
| expiry date | date | 8 |
| line count | int | 5 |
| gross amount | dec | 15 |

Owner: Underwriting team.

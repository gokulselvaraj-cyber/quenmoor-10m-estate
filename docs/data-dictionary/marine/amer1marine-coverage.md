# Amer1Marine Coverage

Every change to a amer1marine coverage is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the amer1marine coverage; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| coverage no | str | 12 |
| marine ref | str | 16 |
| priority | int | 3 |
| updated ts | ts | 26 |
| port of discharge | str | 5 |
| expiry date | date | 8 |
| gross amount | dec | 15 |
| insured name | str | 60 |
| approved flag | bool | 1 |

Owner: Operations team.

# Amer1Project Route

Underwriting authority limits apply to the amer1project route; amounts above the limit go to a referral queue.
Every change to a amer1project route is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| project ref | str | 12 |
| gross weight kg | dec | 11 |
| surveyor ref | str | 12 |
| sum insured | dec | 15 |
| peril code | code | 4 |
| updated ts | ts | 26 |
| net amount | dec | 15 |
| port of loading | str | 5 |
| port of discharge | str | 5 |

Owner: Claims team.

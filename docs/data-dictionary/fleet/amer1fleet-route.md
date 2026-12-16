# Amer1Fleet Route

Underwriting authority limits apply to the amer1fleet route; amounts above the limit go to a referral queue.
The nightly batch picks up open amer1fleet route records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| fleet ref | str | 10 |
| port of discharge | str | 5 |
| voyage ref | str | 16 |
| insured name | str | 60 |
| updated ts | ts | 26 |
| gross amount | dec | 15 |
| peril code | code | 4 |
| created by | str | 12 |
| expiry date | date | 8 |
| remarks | str | 120 |

Owner: Claims team.

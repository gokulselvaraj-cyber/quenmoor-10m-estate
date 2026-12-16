# Amer1Broker Cession

Underwriting authority limits apply to the amer1broker cession; amounts above the limit go to a referral queue.
The nightly batch picks up open amer1broker cession records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| broker ref | str | 10 |
| currency code | code | 3 |
| approved flag | bool | 1 |
| gross weight kg | dec | 11 |
| status code | code | 3 |
| port of discharge | str | 5 |
| updated ts | ts | 26 |
| voyage ref | str | 16 |
| cargo class | code | 4 |

Owner: Underwriting team.

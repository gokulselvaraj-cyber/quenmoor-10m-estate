# Amer1Broker Hold

The amer1broker hold is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the amer1broker hold; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| broker ref | str | 12 |
| contact email | str | 80 |
| currency code | code | 3 |
| line count | int | 5 |
| effective date | date | 8 |
| rate pct | dec | 7 |
| updated ts | ts | 26 |
| cancelled flag | bool | 1 |
| gross weight kg | dec | 11 |
| voyage ref | str | 16 |
| priority | int | 3 |
| surveyor ref | str | 12 |
| port of discharge | str | 5 |

Owner: Finance team.

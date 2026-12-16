# Amer Fleet Manifest

Underwriting authority limits apply to the amer fleet manifest; amounts above the limit go to a referral queue.
The nightly batch picks up open amer fleet manifest records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| fleet ref | str | 16 |
| quantity | int | 9 |
| rate pct | dec | 7 |
| treaty ref | str | 12 |
| currency code | code | 3 |
| peril code | code | 4 |
| port of discharge | str | 5 |
| cancelled flag | bool | 1 |
| net amount | dec | 15 |
| updated ts | ts | 26 |
| priority | int | 3 |

Owner: Operations team.

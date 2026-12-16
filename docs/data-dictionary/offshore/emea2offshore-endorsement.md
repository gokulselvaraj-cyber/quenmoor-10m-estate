# Emea2Offshore Endorsement

Underwriting authority limits apply to the emea2offshore endorsement; amounts above the limit go to a referral queue.
The emea2offshore endorsement is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| endorsement no | str | 12 |
| offshore ref | str | 10 |
| created by | str | 12 |
| gross weight kg | dec | 11 |
| port of loading | str | 5 |
| approved flag | bool | 1 |
| port of discharge | str | 5 |
| broker ref | str | 14 |
| priority | int | 3 |
| updated ts | ts | 26 |
| gross amount | dec | 15 |
| voyage ref | str | 16 |

Owner: Underwriting team.

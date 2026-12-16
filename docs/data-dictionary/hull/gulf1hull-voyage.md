# Gulf1Hull Voyage

Underwriting authority limits apply to the gulf1hull voyage; amounts above the limit go to a referral queue.
The nightly batch picks up open gulf1hull voyage records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| voyage no | str | 12 |
| hull ref | str | 12 |
| surveyor ref | str | 12 |
| container count | int | 5 |
| country code | code | 2 |
| rate pct | dec | 7 |
| created ts | ts | 26 |
| updated ts | ts | 26 |
| approved flag | bool | 1 |
| peril code | code | 4 |
| gross amount | dec | 15 |
| created by | str | 12 |

Owner: Underwriting team.

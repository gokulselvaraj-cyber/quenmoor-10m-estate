# Baltic1Hull Bordereau

The nightly batch picks up open baltic1hull bordereau records and carries them into the bordereau extract.
Underwriting authority limits apply to the baltic1hull bordereau; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| hull ref | str | 10 |
| broker ref | str | 14 |
| voyage ref | str | 16 |
| updated ts | ts | 26 |
| rate pct | dec | 7 |
| cargo class | code | 4 |
| effective date | date | 8 |
| container count | int | 5 |
| priority | int | 3 |
| gross amount | dec | 15 |

Owner: Underwriting team.

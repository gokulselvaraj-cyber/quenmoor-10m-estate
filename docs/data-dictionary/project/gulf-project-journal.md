# Gulf Project Journal

Underwriting authority limits apply to the gulf project journal; amounts above the limit go to a referral queue.
The gulf project journal is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| project ref | str | 12 |
| remarks | str | 120 |
| updated ts | ts | 26 |
| cancelled flag | bool | 1 |
| gross amount | dec | 15 |
| effective date | date | 8 |
| expiry date | date | 8 |
| priority | int | 3 |
| quantity | int | 9 |
| voyage ref | str | 16 |
| rate pct | dec | 7 |
| sum insured | dec | 15 |

Owner: Underwriting team.

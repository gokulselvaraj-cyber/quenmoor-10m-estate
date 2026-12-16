# Levant2Fleet Reserve

The nightly batch picks up open levant2fleet reserve records and carries them into the bordereau extract.
Underwriting authority limits apply to the levant2fleet reserve; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| fleet ref | str | 16 |
| approved flag | bool | 1 |
| treaty ref | str | 12 |
| expiry date | date | 8 |
| container count | int | 5 |
| quantity | int | 9 |
| sum insured | dec | 15 |
| port of loading | str | 5 |
| gross amount | dec | 15 |
| line count | int | 5 |
| updated ts | ts | 26 |
| rate pct | dec | 7 |
| voyage ref | str | 16 |

Owner: Claims team.

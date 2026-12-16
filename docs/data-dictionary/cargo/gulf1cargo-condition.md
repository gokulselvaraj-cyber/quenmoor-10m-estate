# Gulf1Cargo Condition

The nightly batch picks up open gulf1cargo condition records and carries them into the bordereau extract.
The gulf1cargo condition is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| cargo ref | str | 16 |
| gross amount | dec | 15 |
| expiry date | date | 8 |
| insured name | str | 60 |
| port of loading | str | 5 |
| voyage ref | str | 16 |
| lien flag | bool | 1 |
| sum insured | dec | 15 |
| gross weight kg | dec | 11 |
| quantity | int | 9 |
| vessel name | str | 40 |

Owner: Operations team.

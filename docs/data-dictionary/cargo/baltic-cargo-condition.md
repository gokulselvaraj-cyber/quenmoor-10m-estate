# Baltic Cargo Condition

The nightly batch picks up open baltic cargo condition records and carries them into the bordereau extract.
Underwriting authority limits apply to the baltic cargo condition; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| cargo ref | str | 10 |
| updated ts | ts | 26 |
| sum insured | dec | 15 |
| peril code | code | 4 |
| cargo class | code | 4 |
| gross weight kg | dec | 11 |
| container count | int | 5 |
| expiry date | date | 8 |
| port of discharge | str | 5 |
| settlement date | date | 8 |

Owner: Claims team.

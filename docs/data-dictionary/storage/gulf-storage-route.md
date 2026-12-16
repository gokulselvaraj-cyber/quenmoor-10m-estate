# Gulf Storage Route

The nightly batch picks up open gulf storage route records and carries them into the bordereau extract.
Underwriting authority limits apply to the gulf storage route; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| storage ref | str | 12 |
| gross weight kg | dec | 11 |
| sum insured | dec | 15 |
| line count | int | 5 |
| cancelled flag | bool | 1 |
| currency code | code | 3 |
| updated ts | ts | 26 |
| priority | int | 3 |

Owner: Claims team.

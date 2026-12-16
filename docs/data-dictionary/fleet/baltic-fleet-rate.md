# Baltic Fleet Rate

The nightly batch picks up open baltic fleet rate records and carries them into the bordereau extract.
Underwriting authority limits apply to the baltic fleet rate; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| fleet ref | str | 10 |
| expiry date | date | 8 |
| cancelled flag | bool | 1 |
| broker ref | str | 14 |
| deductible amount | dec | 15 |
| gross amount | dec | 15 |
| updated ts | ts | 26 |
| settlement date | date | 8 |
| quantity | int | 9 |

Owner: Claims team.

# Baltic1Offshore Container

Underwriting authority limits apply to the baltic1offshore container; amounts above the limit go to a referral queue.
The nightly batch picks up open baltic1offshore container records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| offshore ref | str | 12 |
| port of loading | str | 5 |
| rate pct | dec | 7 |
| gross amount | dec | 15 |
| quantity | int | 9 |
| gross weight kg | dec | 11 |
| settlement date | date | 8 |
| created ts | ts | 26 |
| status code | code | 3 |
| port of discharge | str | 5 |
| tax amount | dec | 13 |

Owner: Operations team.

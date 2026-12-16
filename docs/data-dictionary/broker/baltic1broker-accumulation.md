# Baltic1Broker Accumulation

The nightly batch picks up open baltic1broker accumulation records and carries them into the bordereau extract.
Underwriting authority limits apply to the baltic1broker accumulation; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| broker ref | str | 16 |
| port of discharge | str | 5 |
| treaty ref | str | 12 |
| status code | code | 3 |
| surveyor ref | str | 12 |
| tax amount | dec | 13 |
| settlement date | date | 8 |
| rate pct | dec | 7 |
| cancelled flag | bool | 1 |
| line count | int | 5 |

Owner: Underwriting team.

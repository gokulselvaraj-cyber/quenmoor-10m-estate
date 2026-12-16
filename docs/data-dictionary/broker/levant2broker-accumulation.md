# Levant2Broker Accumulation

The nightly batch picks up open levant2broker accumulation records and carries them into the bordereau extract.
The nightly batch picks up open levant2broker accumulation records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| broker ref | str | 12 |
| surveyor ref | str | 12 |
| reserve amount | dec | 15 |
| expiry date | date | 8 |
| treaty ref | str | 12 |
| peril code | code | 4 |
| gross weight kg | dec | 11 |
| settlement date | date | 8 |
| remarks | str | 120 |

Owner: Operations team.

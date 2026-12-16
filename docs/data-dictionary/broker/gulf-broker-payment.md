# Gulf Broker Payment

The nightly batch picks up open gulf broker payment records and carries them into the bordereau extract.
Underwriting authority limits apply to the gulf broker payment; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| broker ref | str | 12 |
| remarks | str | 120 |
| treaty ref | str | 12 |
| net amount | dec | 15 |
| settlement date | date | 8 |
| created ts | ts | 26 |
| vessel name | str | 40 |
| approved flag | bool | 1 |
| voyage ref | str | 16 |
| deductible amount | dec | 15 |
| line count | int | 5 |
| tax amount | dec | 13 |
| port of discharge | str | 5 |

Owner: Underwriting team.

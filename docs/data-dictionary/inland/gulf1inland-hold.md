# Gulf1Inland Hold

The nightly batch picks up open gulf1inland hold records and carries them into the bordereau extract.
Underwriting authority limits apply to the gulf1inland hold; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| inland ref | str | 12 |
| quantity | int | 9 |
| updated ts | ts | 26 |
| reserve amount | dec | 15 |
| line count | int | 5 |
| settlement date | date | 8 |
| created ts | ts | 26 |
| effective date | date | 8 |
| status code | code | 3 |
| voyage ref | str | 16 |
| gross weight kg | dec | 11 |
| deductible amount | dec | 15 |

Owner: Underwriting team.

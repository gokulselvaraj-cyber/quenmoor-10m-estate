# Nordic Broker Coverage

The nightly batch picks up open nordic broker coverage records and carries them into the bordereau extract.
Underwriting authority limits apply to the nordic broker coverage; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| coverage no | str | 12 |
| broker ref | str | 12 |
| priority | int | 3 |
| sum insured | dec | 15 |
| treaty ref | str | 12 |
| created ts | ts | 26 |
| line count | int | 5 |
| cancelled flag | bool | 1 |
| settlement date | date | 8 |
| net amount | dec | 15 |
| status code | code | 3 |
| surveyor ref | str | 12 |

Owner: Claims team.

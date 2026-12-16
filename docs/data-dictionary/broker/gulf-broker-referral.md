# Gulf Broker Referral

The nightly batch picks up open gulf broker referral records and carries them into the bordereau extract.
Underwriting authority limits apply to the gulf broker referral; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| broker ref | str | 12 |
| gross weight kg | dec | 11 |
| settlement date | date | 8 |
| net amount | dec | 15 |
| voyage ref | str | 16 |
| line count | int | 5 |
| effective date | date | 8 |
| container count | int | 5 |
| sum insured | dec | 15 |
| insured name | str | 60 |
| reserve amount | dec | 15 |
| updated ts | ts | 26 |
| contact email | str | 80 |

Owner: Underwriting team.

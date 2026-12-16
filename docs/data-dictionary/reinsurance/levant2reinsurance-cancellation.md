# Levant2Reinsurance Cancellation

Underwriting authority limits apply to the levant2reinsurance cancellation; amounts above the limit go to a referral queue.
The nightly batch picks up open levant2reinsurance cancellation records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| cancellation no | str | 12 |
| reinsurance ref | str | 16 |
| status code | code | 3 |
| created ts | ts | 26 |
| country code | code | 2 |
| created by | str | 12 |
| port of loading | str | 5 |
| line count | int | 5 |
| voyage ref | str | 16 |
| contact email | str | 80 |
| expiry date | date | 8 |
| approved flag | bool | 1 |
| remarks | str | 120 |
| deductible amount | dec | 15 |

Owner: Operations team.

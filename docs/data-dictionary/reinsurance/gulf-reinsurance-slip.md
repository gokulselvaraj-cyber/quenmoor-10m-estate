# Gulf Reinsurance Slip

Underwriting authority limits apply to the gulf reinsurance slip; amounts above the limit go to a referral queue.
The nightly batch picks up open gulf reinsurance slip records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| reinsurance ref | str | 12 |
| approved flag | bool | 1 |
| container count | int | 5 |
| created by | str | 12 |
| tax amount | dec | 13 |
| treaty ref | str | 12 |
| surveyor ref | str | 12 |
| voyage ref | str | 16 |
| effective date | date | 8 |
| line count | int | 5 |
| expiry date | date | 8 |
| updated ts | ts | 26 |

Owner: Reinsurance team.

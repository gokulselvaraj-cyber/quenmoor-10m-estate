# Transit Slip

Underwriting authority limits apply to the transit slip; amounts above the limit go to a referral queue.
The nightly batch picks up open transit slip records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| transit ref | str | 12 |
| effective date | date | 8 |
| settlement date | date | 8 |
| expiry date | date | 8 |
| sum insured | dec | 15 |
| remarks | str | 120 |
| surveyor ref | str | 12 |
| cargo class | code | 4 |
| voyage ref | str | 16 |

Owner: Underwriting team.

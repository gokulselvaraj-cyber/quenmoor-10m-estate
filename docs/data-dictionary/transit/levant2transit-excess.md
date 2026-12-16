# Levant2Transit Excess

The nightly batch picks up open levant2transit excess records and carries them into the bordereau extract.
Underwriting authority limits apply to the levant2transit excess; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| transit ref | str | 10 |
| approved flag | bool | 1 |
| sum insured | dec | 15 |
| peril code | code | 4 |
| effective date | date | 8 |
| voyage ref | str | 16 |
| settlement date | date | 8 |
| treaty ref | str | 12 |

Owner: Claims team.

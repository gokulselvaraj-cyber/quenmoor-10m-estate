# Nordic Transit Incident

The nightly batch picks up open nordic transit incident records and carries them into the bordereau extract.
Underwriting authority limits apply to the nordic transit incident; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| transit ref | str | 16 |
| priority | int | 3 |
| settlement date | date | 8 |
| insured name | str | 60 |
| effective date | date | 8 |
| net amount | dec | 15 |
| tax amount | dec | 13 |
| created by | str | 12 |
| remarks | str | 120 |
| cancelled flag | bool | 1 |
| gross amount | dec | 15 |
| contact email | str | 80 |

Owner: Finance team.

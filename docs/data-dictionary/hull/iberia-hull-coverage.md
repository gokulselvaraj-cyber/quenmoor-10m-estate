# Iberia Hull Coverage

The nightly batch picks up open iberia hull coverage records and carries them into the bordereau extract.
Underwriting authority limits apply to the iberia hull coverage; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| coverage no | str | 12 |
| hull ref | str | 12 |
| vessel name | str | 40 |
| insured name | str | 60 |
| port of loading | str | 5 |
| cargo class | code | 4 |
| priority | int | 3 |
| expiry date | date | 8 |
| country code | code | 2 |
| created by | str | 12 |
| gross amount | dec | 15 |
| settlement date | date | 8 |
| tax amount | dec | 13 |
| surveyor ref | str | 12 |

Owner: Operations team.

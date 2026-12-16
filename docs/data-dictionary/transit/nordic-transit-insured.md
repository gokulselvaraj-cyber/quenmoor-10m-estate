# Nordic Transit Insured

The nightly batch picks up open nordic transit insured records and carries them into the bordereau extract.
Underwriting authority limits apply to the nordic transit insured; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| transit ref | str | 16 |
| port of discharge | str | 5 |
| net amount | dec | 15 |
| priority | int | 3 |
| port of loading | str | 5 |
| insured name | str | 60 |
| reserve amount | dec | 15 |
| settlement date | date | 8 |
| broker ref | str | 14 |

Owner: Claims team.

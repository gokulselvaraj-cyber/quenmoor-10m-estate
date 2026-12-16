# Nordic1Hull Port

The nightly batch picks up open nordic1hull port records and carries them into the bordereau extract.
Underwriting authority limits apply to the nordic1hull port; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| hull ref | str | 10 |
| gross amount | dec | 15 |
| insured name | str | 60 |
| priority | int | 3 |
| settlement date | date | 8 |
| broker ref | str | 14 |
| container count | int | 5 |
| effective date | date | 8 |
| expiry date | date | 8 |
| voyage ref | str | 16 |
| currency code | code | 3 |
| surveyor ref | str | 12 |
| cancelled flag | bool | 1 |

Owner: Finance team.

# Amer Reinsurance Lineslip

The nightly batch picks up open amer reinsurance lineslip records and carries them into the bordereau extract.
Underwriting authority limits apply to the amer reinsurance lineslip; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| reinsurance ref | str | 12 |
| settlement date | date | 8 |
| surveyor ref | str | 12 |
| updated ts | ts | 26 |
| net amount | dec | 15 |
| gross amount | dec | 15 |
| reserve amount | dec | 15 |
| broker ref | str | 14 |
| created ts | ts | 26 |
| port of loading | str | 5 |
| tax amount | dec | 13 |
| effective date | date | 8 |

Owner: Reinsurance team.

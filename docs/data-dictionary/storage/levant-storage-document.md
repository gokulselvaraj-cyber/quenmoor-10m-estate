# Levant Storage Document

The nightly batch picks up open levant storage document records and carries them into the bordereau extract.
Underwriting authority limits apply to the levant storage document; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| storage ref | str | 10 |
| surveyor ref | str | 12 |
| reserve amount | dec | 15 |
| port of discharge | str | 5 |
| broker ref | str | 14 |
| effective date | date | 8 |
| gross amount | dec | 15 |
| gross weight kg | dec | 11 |
| port of loading | str | 5 |
| quantity | int | 9 |
| container count | int | 5 |
| settlement date | date | 8 |

Owner: Reinsurance team.

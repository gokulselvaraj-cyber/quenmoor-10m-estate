# Iberia1Fleet Lineslip

Underwriting authority limits apply to the iberia1fleet lineslip; amounts above the limit go to a referral queue.
The nightly batch picks up open iberia1fleet lineslip records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| fleet ref | str | 12 |
| remarks | str | 120 |
| settlement date | date | 8 |
| effective date | date | 8 |
| reserve amount | dec | 15 |
| gross weight kg | dec | 11 |
| voyage ref | str | 16 |
| cancelled flag | bool | 1 |

Owner: Reinsurance team.

# Iberia1Fleet Vessel

The nightly batch picks up open iberia1fleet vessel records and carries them into the bordereau extract.
Underwriting authority limits apply to the iberia1fleet vessel; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| vessel no | str | 12 |
| fleet ref | str | 10 |
| lien flag | bool | 1 |
| created by | str | 12 |
| line count | int | 5 |
| settlement date | date | 8 |
| treaty ref | str | 12 |
| deductible amount | dec | 15 |
| surveyor ref | str | 12 |

Owner: Reinsurance team.

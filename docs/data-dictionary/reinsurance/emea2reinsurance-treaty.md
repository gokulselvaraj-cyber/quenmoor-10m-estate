# Emea2Reinsurance Treaty

The emea2reinsurance treaty is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the emea2reinsurance treaty; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| treaty no | str | 12 |
| reinsurance ref | str | 10 |
| lien flag | bool | 1 |
| created by | str | 12 |
| effective date | date | 8 |
| priority | int | 3 |
| container count | int | 5 |
| quantity | int | 9 |
| surveyor ref | str | 12 |
| settlement date | date | 8 |
| line count | int | 5 |

Owner: Reinsurance team.

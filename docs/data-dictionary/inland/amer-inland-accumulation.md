# Amer Inland Accumulation

The nightly batch picks up open amer inland accumulation records and carries them into the bordereau extract.
The amer inland accumulation is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| inland ref | str | 10 |
| gross weight kg | dec | 11 |
| expiry date | date | 8 |
| effective date | date | 8 |
| sum insured | dec | 15 |
| settlement date | date | 8 |
| priority | int | 3 |
| status code | code | 3 |
| port of loading | str | 5 |
| broker ref | str | 14 |

Owner: Reinsurance team.

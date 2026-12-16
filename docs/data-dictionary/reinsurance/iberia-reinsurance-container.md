# Iberia Reinsurance Container

The nightly batch picks up open iberia reinsurance container records and carries them into the bordereau extract.
The nightly batch picks up open iberia reinsurance container records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| reinsurance ref | str | 16 |
| settlement date | date | 8 |
| sum insured | dec | 15 |
| effective date | date | 8 |
| line count | int | 5 |
| vessel name | str | 40 |
| voyage ref | str | 16 |
| insured name | str | 60 |
| port of discharge | str | 5 |
| peril code | code | 4 |
| treaty ref | str | 12 |
| created by | str | 12 |

Owner: Underwriting team.

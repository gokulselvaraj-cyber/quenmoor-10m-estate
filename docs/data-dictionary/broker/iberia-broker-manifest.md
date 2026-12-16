# Iberia Broker Manifest

Underwriting authority limits apply to the iberia broker manifest; amounts above the limit go to a referral queue.
The nightly batch picks up open iberia broker manifest records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| broker ref | str | 12 |
| cancelled flag | bool | 1 |
| gross weight kg | dec | 11 |
| sum insured | dec | 15 |
| created by | str | 12 |
| line count | int | 5 |
| port of loading | str | 5 |
| created ts | ts | 26 |
| status code | code | 3 |
| effective date | date | 8 |
| settlement date | date | 8 |

Owner: Operations team.

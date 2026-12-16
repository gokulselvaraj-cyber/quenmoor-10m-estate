# Apac Reinsurance Incident

Underwriting authority limits apply to the apac reinsurance incident; amounts above the limit go to a referral queue.
The nightly batch picks up open apac reinsurance incident records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| reinsurance ref | str | 10 |
| settlement date | date | 8 |
| priority | int | 3 |
| updated ts | ts | 26 |
| created by | str | 12 |
| contact email | str | 80 |
| port of discharge | str | 5 |
| effective date | date | 8 |
| cargo class | code | 4 |
| gross weight kg | dec | 11 |

Owner: Underwriting team.

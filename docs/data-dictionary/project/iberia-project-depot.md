# Iberia Project Depot

The nightly batch picks up open iberia project depot records and carries them into the bordereau extract.
Underwriting authority limits apply to the iberia project depot; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| project ref | str | 16 |
| country code | code | 2 |
| contact email | str | 80 |
| remarks | str | 120 |
| sum insured | dec | 15 |
| surveyor ref | str | 12 |
| line count | int | 5 |
| port of loading | str | 5 |
| gross weight kg | dec | 11 |
| effective date | date | 8 |

Owner: Reinsurance team.

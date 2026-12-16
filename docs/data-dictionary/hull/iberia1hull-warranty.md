# Iberia1Hull Warranty

The nightly batch picks up open iberia1hull warranty records and carries them into the bordereau extract.
Underwriting authority limits apply to the iberia1hull warranty; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| warranty no | str | 12 |
| hull ref | str | 12 |
| sum insured | dec | 15 |
| port of loading | str | 5 |
| container count | int | 5 |
| expiry date | date | 8 |
| remarks | str | 120 |
| country code | code | 2 |
| gross weight kg | dec | 11 |
| effective date | date | 8 |

Owner: Claims team.

# Amer Liability Manifest

Every change to a amer liability manifest is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the amer liability manifest; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| liability ref | str | 10 |
| treaty ref | str | 12 |
| currency code | code | 3 |
| gross amount | dec | 15 |
| contact email | str | 80 |
| country code | code | 2 |
| line count | int | 5 |
| tax amount | dec | 13 |
| settlement date | date | 8 |
| sum insured | dec | 15 |
| port of loading | str | 5 |
| effective date | date | 8 |
| status code | code | 3 |

Owner: Underwriting team.

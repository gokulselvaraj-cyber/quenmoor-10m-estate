# Levant Transit Manifest

Underwriting authority limits apply to the levant transit manifest; amounts above the limit go to a referral queue.
Every change to a levant transit manifest is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| transit ref | str | 10 |
| status code | code | 3 |
| gross amount | dec | 15 |
| container count | int | 5 |
| effective date | date | 8 |
| cargo class | code | 4 |
| broker ref | str | 14 |
| settlement date | date | 8 |
| sum insured | dec | 15 |
| cancelled flag | bool | 1 |

Owner: Reinsurance team.

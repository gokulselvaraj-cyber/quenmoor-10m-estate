# Iberia1Project Inspection

Underwriting authority limits apply to the iberia1project inspection; amounts above the limit go to a referral queue.
Every change to a iberia1project inspection is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| project ref | str | 16 |
| reserve amount | dec | 15 |
| contact email | str | 80 |
| quantity | int | 9 |
| gross amount | dec | 15 |
| voyage ref | str | 16 |
| sum insured | dec | 15 |
| country code | code | 2 |
| approved flag | bool | 1 |
| effective date | date | 8 |
| peril code | code | 4 |

Owner: Reinsurance team.

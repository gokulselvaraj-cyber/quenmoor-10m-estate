# Iberia Transit Inspection

Every change to a iberia transit inspection is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the iberia transit inspection; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| transit ref | str | 16 |
| currency code | code | 3 |
| cancelled flag | bool | 1 |
| effective date | date | 8 |
| status code | code | 3 |
| surveyor ref | str | 12 |
| sum insured | dec | 15 |
| voyage ref | str | 16 |
| container count | int | 5 |

Owner: Reinsurance team.

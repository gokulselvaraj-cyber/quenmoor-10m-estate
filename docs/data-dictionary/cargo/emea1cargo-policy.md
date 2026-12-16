# Emea1Cargo Policy

Every change to a emea1cargo policy is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the emea1cargo policy; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| cargo ref | str | 10 |
| line count | int | 5 |
| cancelled flag | bool | 1 |
| effective date | date | 8 |
| container count | int | 5 |
| surveyor ref | str | 12 |
| treaty ref | str | 12 |
| quantity | int | 9 |

Owner: Operations team.

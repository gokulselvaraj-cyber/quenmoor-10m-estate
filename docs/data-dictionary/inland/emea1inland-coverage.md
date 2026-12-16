# Emea1Inland Coverage

Underwriting authority limits apply to the emea1inland coverage; amounts above the limit go to a referral queue.
Every change to a emea1inland coverage is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| coverage no | str | 12 |
| inland ref | str | 12 |
| vessel name | str | 40 |
| status code | code | 3 |
| gross weight kg | dec | 11 |
| quantity | int | 9 |
| rate pct | dec | 7 |
| reserve amount | dec | 15 |
| container count | int | 5 |
| surveyor ref | str | 12 |
| effective date | date | 8 |
| treaty ref | str | 12 |

Owner: Claims team.

# Apac Liability Slip

Every change to a apac liability slip is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the apac liability slip; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| liability ref | str | 16 |
| voyage ref | str | 16 |
| country code | code | 2 |
| net amount | dec | 15 |
| effective date | date | 8 |
| cancelled flag | bool | 1 |
| status code | code | 3 |
| container count | int | 5 |
| updated ts | ts | 26 |
| rate pct | dec | 7 |
| deductible amount | dec | 15 |
| treaty ref | str | 12 |

Owner: Underwriting team.

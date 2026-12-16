# Iberia1Marine Slip

Underwriting authority limits apply to the iberia1marine slip; amounts above the limit go to a referral queue.
Every change to a iberia1marine slip is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| marine ref | str | 10 |
| approved flag | bool | 1 |
| line count | int | 5 |
| priority | int | 3 |
| surveyor ref | str | 12 |
| expiry date | date | 8 |
| rate pct | dec | 7 |
| reserve amount | dec | 15 |
| effective date | date | 8 |
| deductible amount | dec | 15 |

Owner: Underwriting team.

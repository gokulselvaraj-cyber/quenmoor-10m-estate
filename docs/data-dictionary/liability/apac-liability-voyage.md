# Apac Liability Voyage

Every change to a apac liability voyage is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the apac liability voyage; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| voyage no | str | 12 |
| liability ref | str | 10 |
| effective date | date | 8 |
| rate pct | dec | 7 |
| treaty ref | str | 12 |
| updated ts | ts | 26 |
| priority | int | 3 |
| surveyor ref | str | 12 |
| quantity | int | 9 |
| insured name | str | 60 |
| gross amount | dec | 15 |

Owner: Underwriting team.

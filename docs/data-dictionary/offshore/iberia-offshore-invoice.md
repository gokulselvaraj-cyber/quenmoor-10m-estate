# Iberia Offshore Invoice

Underwriting authority limits apply to the iberia offshore invoice; amounts above the limit go to a referral queue.
Every change to a iberia offshore invoice is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| offshore ref | str | 12 |
| insured name | str | 60 |
| net amount | dec | 15 |
| rate pct | dec | 7 |
| sum insured | dec | 15 |
| remarks | str | 120 |
| approved flag | bool | 1 |
| port of loading | str | 5 |
| expiry date | date | 8 |
| priority | int | 3 |
| treaty ref | str | 12 |

Owner: Claims team.

# Iberia Project Journal

Underwriting authority limits apply to the iberia project journal; amounts above the limit go to a referral queue.
Every change to a iberia project journal is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| project ref | str | 16 |
| insured name | str | 60 |
| net amount | dec | 15 |
| remarks | str | 120 |
| line count | int | 5 |
| approved flag | bool | 1 |
| cancelled flag | bool | 1 |
| voyage ref | str | 16 |
| port of loading | str | 5 |
| rate pct | dec | 7 |

Owner: Operations team.

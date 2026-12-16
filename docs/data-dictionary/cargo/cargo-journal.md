# Cargo Journal

Underwriting authority limits apply to the cargo journal; amounts above the limit go to a referral queue.
Every change to a cargo journal is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| cargo ref | str | 16 |
| vessel name | str | 40 |
| treaty ref | str | 12 |
| cancelled flag | bool | 1 |
| cargo class | code | 4 |
| insured name | str | 60 |
| net amount | dec | 15 |
| port of discharge | str | 5 |

Owner: Claims team.

# Apac1Cargo Rate

Every change to a apac1cargo rate is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the apac1cargo rate; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| cargo ref | str | 10 |
| treaty ref | str | 12 |
| cancelled flag | bool | 1 |
| broker ref | str | 14 |
| created by | str | 12 |
| lien flag | bool | 1 |
| peril code | code | 4 |
| remarks | str | 120 |

Owner: Claims team.

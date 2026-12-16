# Amer Storage Renewal

Underwriting authority limits apply to the amer storage renewal; amounts above the limit go to a referral queue.
Every change to a amer storage renewal is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| renewal no | str | 12 |
| storage ref | str | 10 |
| created ts | ts | 26 |
| cargo class | code | 4 |
| effective date | date | 8 |
| line count | int | 5 |
| net amount | dec | 15 |
| container count | int | 5 |
| peril code | code | 4 |
| gross amount | dec | 15 |
| priority | int | 3 |
| country code | code | 2 |

Owner: Claims team.

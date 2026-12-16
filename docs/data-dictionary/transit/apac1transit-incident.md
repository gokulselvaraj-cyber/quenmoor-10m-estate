# Apac1Transit Incident

Finance reconciles the apac1transit incident totals against the ledger at the end of each period.
Underwriting authority limits apply to the apac1transit incident; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| transit ref | str | 10 |
| remarks | str | 120 |
| voyage ref | str | 16 |
| status code | code | 3 |
| cargo class | code | 4 |
| port of discharge | str | 5 |
| vessel name | str | 40 |
| net amount | dec | 15 |
| surveyor ref | str | 12 |

Owner: Claims team.

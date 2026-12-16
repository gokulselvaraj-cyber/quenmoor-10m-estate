# Gulf1Cargo Port

Every change to a gulf1cargo port is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the gulf1cargo port; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| cargo ref | str | 10 |
| port of discharge | str | 5 |
| cargo class | code | 4 |
| gross amount | dec | 15 |
| reserve amount | dec | 15 |
| status code | code | 3 |
| net amount | dec | 15 |
| cancelled flag | bool | 1 |

Owner: Reinsurance team.

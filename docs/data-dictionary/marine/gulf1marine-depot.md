# Gulf1Marine Depot

Every change to a gulf1marine depot is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the gulf1marine depot; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| marine ref | str | 12 |
| gross weight kg | dec | 11 |
| vessel name | str | 40 |
| insured name | str | 60 |
| cargo class | code | 4 |
| approved flag | bool | 1 |
| line count | int | 5 |
| treaty ref | str | 12 |
| cancelled flag | bool | 1 |
| port of loading | str | 5 |
| sum insured | dec | 15 |
| gross amount | dec | 15 |

Owner: Underwriting team.

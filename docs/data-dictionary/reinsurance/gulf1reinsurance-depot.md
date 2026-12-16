# Gulf1Reinsurance Depot

Every change to a gulf1reinsurance depot is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the gulf1reinsurance depot; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| reinsurance ref | str | 12 |
| updated ts | ts | 26 |
| port of discharge | str | 5 |
| cargo class | code | 4 |
| vessel name | str | 40 |
| gross weight kg | dec | 11 |
| line count | int | 5 |
| surveyor ref | str | 12 |
| gross amount | dec | 15 |
| net amount | dec | 15 |
| priority | int | 3 |
| effective date | date | 8 |
| lien flag | bool | 1 |

Owner: Operations team.

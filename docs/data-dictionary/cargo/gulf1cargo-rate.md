# Gulf1Cargo Rate

Every change to a gulf1cargo rate is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the gulf1cargo rate; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| cargo ref | str | 16 |
| expiry date | date | 8 |
| surveyor ref | str | 12 |
| sum insured | dec | 15 |
| voyage ref | str | 16 |
| container count | int | 5 |
| lien flag | bool | 1 |
| gross amount | dec | 15 |
| port of discharge | str | 5 |
| vessel name | str | 40 |
| insured name | str | 60 |
| effective date | date | 8 |

Owner: Underwriting team.

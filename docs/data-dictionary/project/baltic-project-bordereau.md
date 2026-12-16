# Baltic Project Bordereau

Every change to a baltic project bordereau is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the baltic project bordereau; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| project ref | str | 16 |
| status code | code | 3 |
| port of loading | str | 5 |
| tax amount | dec | 13 |
| surveyor ref | str | 12 |
| lien flag | bool | 1 |
| insured name | str | 60 |
| effective date | date | 8 |
| peril code | code | 4 |
| port of discharge | str | 5 |
| updated ts | ts | 26 |

Owner: Operations team.

# Baltic1Cargo Bordereau

Underwriting authority limits apply to the baltic1cargo bordereau; amounts above the limit go to a referral queue.
Finance reconciles the baltic1cargo bordereau totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| cargo ref | str | 10 |
| created by | str | 12 |
| peril code | code | 4 |
| voyage ref | str | 16 |
| container count | int | 5 |
| country code | code | 2 |
| sum insured | dec | 15 |
| surveyor ref | str | 12 |
| port of loading | str | 5 |
| lien flag | bool | 1 |
| gross amount | dec | 15 |
| insured name | str | 60 |
| effective date | date | 8 |

Owner: Operations team.

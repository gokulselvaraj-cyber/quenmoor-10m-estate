# Nordic Broker Bordereau

Underwriting authority limits apply to the nordic broker bordereau; amounts above the limit go to a referral queue.
The nightly batch picks up open nordic broker bordereau records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| broker ref | str | 10 |
| insured name | str | 60 |
| container count | int | 5 |
| rate pct | dec | 7 |
| updated ts | ts | 26 |
| quantity | int | 9 |
| effective date | date | 8 |
| port of loading | str | 5 |
| gross amount | dec | 15 |
| vessel name | str | 40 |
| cargo class | code | 4 |

Owner: Reinsurance team.

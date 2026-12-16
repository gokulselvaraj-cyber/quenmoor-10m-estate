# Nordic1Marine Condition

Underwriting authority limits apply to the nordic1marine condition; amounts above the limit go to a referral queue.
The nightly batch picks up open nordic1marine condition records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| marine ref | str | 16 |
| deductible amount | dec | 15 |
| port of loading | str | 5 |
| cargo class | code | 4 |
| gross amount | dec | 15 |
| effective date | date | 8 |
| broker ref | str | 14 |
| peril code | code | 4 |
| expiry date | date | 8 |
| rate pct | dec | 7 |
| lien flag | bool | 1 |
| container count | int | 5 |

Owner: Finance team.

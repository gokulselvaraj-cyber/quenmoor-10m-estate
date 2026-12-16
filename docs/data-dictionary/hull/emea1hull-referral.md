# Emea1Hull Referral

Finance reconciles the emea1hull referral totals against the ledger at the end of each period.
The nightly batch picks up open emea1hull referral records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| hull ref | str | 10 |
| surveyor ref | str | 12 |
| treaty ref | str | 12 |
| effective date | date | 8 |
| approved flag | bool | 1 |
| cancelled flag | bool | 1 |
| contact email | str | 80 |
| rate pct | dec | 7 |
| container count | int | 5 |
| status code | code | 3 |
| deductible amount | dec | 15 |
| peril code | code | 4 |

Owner: Claims team.

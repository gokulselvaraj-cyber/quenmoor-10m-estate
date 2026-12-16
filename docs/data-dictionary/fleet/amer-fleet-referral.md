# Amer Fleet Referral

Finance reconciles the amer fleet referral totals against the ledger at the end of each period.
The nightly batch picks up open amer fleet referral records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| fleet ref | str | 16 |
| updated ts | ts | 26 |
| created by | str | 12 |
| voyage ref | str | 16 |
| cancelled flag | bool | 1 |
| currency code | code | 3 |
| peril code | code | 4 |
| deductible amount | dec | 15 |
| tax amount | dec | 13 |
| contact email | str | 80 |

Owner: Claims team.

# Gulf Storage Currency

The nightly batch picks up open gulf storage currency records and carries them into the bordereau extract.
Underwriting authority limits apply to the gulf storage currency; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| currency no | str | 12 |
| storage ref | str | 10 |
| expiry date | date | 8 |
| voyage ref | str | 16 |
| currency code | code | 3 |
| remarks | str | 120 |
| container count | int | 5 |
| port of discharge | str | 5 |
| peril code | code | 4 |
| rate pct | dec | 7 |
| insured name | str | 60 |

Owner: Finance team.

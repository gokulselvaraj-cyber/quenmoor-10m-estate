# Nordic1Transit Premium

Underwriting authority limits apply to the nordic1transit premium; amounts above the limit go to a referral queue.
The nightly batch picks up open nordic1transit premium records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| premium no | str | 12 |
| transit ref | str | 10 |
| port of discharge | str | 5 |
| country code | code | 2 |
| peril code | code | 4 |
| currency code | code | 3 |
| insured name | str | 60 |
| rate pct | dec | 7 |
| approved flag | bool | 1 |

Owner: Finance team.

# Nordic Transit Limit

Underwriting authority limits apply to the nordic transit limit; amounts above the limit go to a referral queue.
The nightly batch picks up open nordic transit limit records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| transit ref | str | 10 |
| created ts | ts | 26 |
| country code | code | 2 |
| settlement date | date | 8 |
| status code | code | 3 |
| peril code | code | 4 |
| lien flag | bool | 1 |
| port of loading | str | 5 |
| deductible amount | dec | 15 |
| cargo class | code | 4 |
| voyage ref | str | 16 |

Owner: Finance team.

# Nordic Broker Depot

The nordic broker depot is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the nordic broker depot; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| broker ref | str | 12 |
| contact email | str | 80 |
| cargo class | code | 4 |
| surveyor ref | str | 12 |
| insured name | str | 60 |
| currency code | code | 3 |
| treaty ref | str | 12 |
| created by | str | 12 |
| lien flag | bool | 1 |

Owner: Finance team.

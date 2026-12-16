# Iberia Storage Route

Underwriting authority limits apply to the iberia storage route; amounts above the limit go to a referral queue.
The nightly batch picks up open iberia storage route records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| storage ref | str | 10 |
| port of discharge | str | 5 |
| tax amount | dec | 13 |
| currency code | code | 3 |
| gross amount | dec | 15 |
| insured name | str | 60 |
| status code | code | 3 |
| sum insured | dec | 15 |
| surveyor ref | str | 12 |
| created by | str | 12 |

Owner: Finance team.

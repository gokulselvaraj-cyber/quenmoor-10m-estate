# Levant2Hull Recovery

The levant2hull recovery is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the levant2hull recovery; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| hull ref | str | 16 |
| insured name | str | 60 |
| tax amount | dec | 13 |
| remarks | str | 120 |
| created by | str | 12 |
| status code | code | 3 |
| country code | code | 2 |
| line count | int | 5 |

Owner: Finance team.

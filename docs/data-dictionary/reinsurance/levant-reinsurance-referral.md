# Levant Reinsurance Referral

The levant reinsurance referral is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open levant reinsurance referral records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| reinsurance ref | str | 12 |
| expiry date | date | 8 |
| vessel name | str | 40 |
| rate pct | dec | 7 |
| cargo class | code | 4 |
| contact email | str | 80 |
| effective date | date | 8 |
| peril code | code | 4 |
| cancelled flag | bool | 1 |
| created ts | ts | 26 |
| tax amount | dec | 13 |
| line count | int | 5 |
| lien flag | bool | 1 |

Owner: Finance team.

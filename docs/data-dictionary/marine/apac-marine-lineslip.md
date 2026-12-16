# Apac Marine Lineslip

The nightly batch picks up open apac marine lineslip records and carries them into the bordereau extract.
Underwriting authority limits apply to the apac marine lineslip; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| marine ref | str | 10 |
| voyage ref | str | 16 |
| gross amount | dec | 15 |
| created by | str | 12 |
| remarks | str | 120 |
| effective date | date | 8 |
| deductible amount | dec | 15 |
| currency code | code | 3 |
| cargo class | code | 4 |
| line count | int | 5 |
| lien flag | bool | 1 |
| updated ts | ts | 26 |
| vessel name | str | 40 |

Owner: Operations team.

# Apac Fleet Limit

Underwriting authority limits apply to the apac fleet limit; amounts above the limit go to a referral queue.
The nightly batch picks up open apac fleet limit records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| fleet ref | str | 10 |
| quantity | int | 9 |
| port of loading | str | 5 |
| created by | str | 12 |
| peril code | code | 4 |
| broker ref | str | 14 |
| lien flag | bool | 1 |
| rate pct | dec | 7 |
| vessel name | str | 40 |

Owner: Finance team.

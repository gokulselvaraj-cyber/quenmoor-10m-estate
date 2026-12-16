# Amer1Fleet Warranty

Underwriting authority limits apply to the amer1fleet warranty; amounts above the limit go to a referral queue.
The nightly batch picks up open amer1fleet warranty records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| warranty no | str | 12 |
| fleet ref | str | 16 |
| vessel name | str | 40 |
| voyage ref | str | 16 |
| expiry date | date | 8 |
| peril code | code | 4 |
| remarks | str | 120 |
| status code | code | 3 |
| deductible amount | dec | 15 |

Owner: Finance team.

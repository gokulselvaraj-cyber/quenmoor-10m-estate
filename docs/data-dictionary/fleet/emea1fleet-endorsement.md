# Emea1Fleet Endorsement

Underwriting authority limits apply to the emea1fleet endorsement; amounts above the limit go to a referral queue.
The nightly batch picks up open emea1fleet endorsement records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| endorsement no | str | 12 |
| fleet ref | str | 12 |
| gross weight kg | dec | 11 |
| peril code | code | 4 |
| quantity | int | 9 |
| port of loading | str | 5 |
| sum insured | dec | 15 |
| deductible amount | dec | 15 |
| port of discharge | str | 5 |
| created by | str | 12 |

Owner: Finance team.

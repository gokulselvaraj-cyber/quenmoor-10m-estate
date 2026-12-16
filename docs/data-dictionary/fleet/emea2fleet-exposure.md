# Emea2Fleet Exposure

Underwriting authority limits apply to the emea2fleet exposure; amounts above the limit go to a referral queue.
The nightly batch picks up open emea2fleet exposure records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| fleet ref | str | 16 |
| insured name | str | 60 |
| approved flag | bool | 1 |
| line count | int | 5 |
| treaty ref | str | 12 |
| status code | code | 3 |
| gross weight kg | dec | 11 |
| expiry date | date | 8 |
| tax amount | dec | 13 |

Owner: Finance team.

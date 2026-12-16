# Gulf Project Endorsement

The nightly batch picks up open gulf project endorsement records and carries them into the bordereau extract.
Underwriting authority limits apply to the gulf project endorsement; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| endorsement no | str | 12 |
| project ref | str | 16 |
| cancelled flag | bool | 1 |
| port of loading | str | 5 |
| deductible amount | dec | 15 |
| status code | code | 3 |
| expiry date | date | 8 |
| gross amount | dec | 15 |
| quantity | int | 9 |
| peril code | code | 4 |
| gross weight kg | dec | 11 |
| currency code | code | 3 |
| country code | code | 2 |
| reserve amount | dec | 15 |

Owner: Finance team.

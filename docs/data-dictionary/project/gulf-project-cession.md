# Gulf Project Cession

The nightly batch picks up open gulf project cession records and carries them into the bordereau extract.
Underwriting authority limits apply to the gulf project cession; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| project ref | str | 12 |
| deductible amount | dec | 15 |
| cargo class | code | 4 |
| peril code | code | 4 |
| cancelled flag | bool | 1 |
| sum insured | dec | 15 |
| expiry date | date | 8 |
| vessel name | str | 40 |
| reserve amount | dec | 15 |
| effective date | date | 8 |

Owner: Finance team.

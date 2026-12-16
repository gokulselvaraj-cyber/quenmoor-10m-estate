# Baltic Reinsurance Container

Underwriting authority limits apply to the baltic reinsurance container; amounts above the limit go to a referral queue.
The nightly batch picks up open baltic reinsurance container records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| reinsurance ref | str | 12 |
| country code | code | 2 |
| deductible amount | dec | 15 |
| reserve amount | dec | 15 |
| broker ref | str | 14 |
| peril code | code | 4 |
| sum insured | dec | 15 |
| vessel name | str | 40 |
| settlement date | date | 8 |
| created by | str | 12 |
| voyage ref | str | 16 |
| remarks | str | 120 |
| cargo class | code | 4 |

Owner: Reinsurance team.

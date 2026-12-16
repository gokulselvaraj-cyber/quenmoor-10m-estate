# Emea1Reinsurance Insured

The nightly batch picks up open emea1reinsurance insured records and carries them into the bordereau extract.
Underwriting authority limits apply to the emea1reinsurance insured; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| reinsurance ref | str | 12 |
| priority | int | 3 |
| quantity | int | 9 |
| settlement date | date | 8 |
| approved flag | bool | 1 |
| gross amount | dec | 15 |
| updated ts | ts | 26 |
| peril code | code | 4 |
| deductible amount | dec | 15 |
| port of discharge | str | 5 |
| remarks | str | 120 |

Owner: Reinsurance team.

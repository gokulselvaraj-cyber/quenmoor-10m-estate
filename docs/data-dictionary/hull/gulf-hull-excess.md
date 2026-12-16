# Gulf Hull Excess

Underwriting authority limits apply to the gulf hull excess; amounts above the limit go to a referral queue.
The nightly batch picks up open gulf hull excess records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| hull ref | str | 10 |
| container count | int | 5 |
| sum insured | dec | 15 |
| cancelled flag | bool | 1 |
| remarks | str | 120 |
| deductible amount | dec | 15 |
| port of discharge | str | 5 |
| vessel name | str | 40 |
| net amount | dec | 15 |
| approved flag | bool | 1 |
| peril code | code | 4 |
| reserve amount | dec | 15 |

Owner: Reinsurance team.

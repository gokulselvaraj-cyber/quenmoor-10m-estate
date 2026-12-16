# Gulf Marine Renewal

Underwriting authority limits apply to the gulf marine renewal; amounts above the limit go to a referral queue.
The nightly batch picks up open gulf marine renewal records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| renewal no | str | 12 |
| marine ref | str | 12 |
| deductible amount | dec | 15 |
| line count | int | 5 |
| expiry date | date | 8 |
| sum insured | dec | 15 |
| status code | code | 3 |
| port of discharge | str | 5 |
| net amount | dec | 15 |
| quantity | int | 9 |

Owner: Underwriting team.

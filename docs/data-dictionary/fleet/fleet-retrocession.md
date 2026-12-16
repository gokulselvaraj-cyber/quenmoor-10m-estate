# Fleet Retrocession

Underwriting authority limits apply to the fleet retrocession; amounts above the limit go to a referral queue.
The nightly batch picks up open fleet retrocession records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| retrocession no | str | 12 |
| fleet ref | str | 12 |
| country code | code | 2 |
| effective date | date | 8 |
| deductible amount | dec | 15 |
| insured name | str | 60 |
| surveyor ref | str | 12 |
| quantity | int | 9 |
| remarks | str | 120 |
| updated ts | ts | 26 |
| port of loading | str | 5 |

Owner: Underwriting team.

# Gulf1Liability Port

The nightly batch picks up open gulf1liability port records and carries them into the bordereau extract.
Underwriting authority limits apply to the gulf1liability port; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| liability ref | str | 12 |
| settlement date | date | 8 |
| surveyor ref | str | 12 |
| tax amount | dec | 13 |
| container count | int | 5 |
| status code | code | 3 |
| insured name | str | 60 |
| vessel name | str | 40 |
| remarks | str | 120 |

Owner: Underwriting team.

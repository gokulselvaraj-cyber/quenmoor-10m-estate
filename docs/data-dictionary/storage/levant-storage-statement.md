# Levant Storage Statement

Underwriting authority limits apply to the levant storage statement; amounts above the limit go to a referral queue.
The nightly batch picks up open levant storage statement records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| storage ref | str | 10 |
| settlement date | date | 8 |
| reserve amount | dec | 15 |
| status code | code | 3 |
| insured name | str | 60 |
| peril code | code | 4 |
| currency code | code | 3 |
| created by | str | 12 |
| effective date | date | 8 |

Owner: Reinsurance team.

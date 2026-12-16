# Levant Liability Document

The nightly batch picks up open levant liability document records and carries them into the bordereau extract.
Underwriting authority limits apply to the levant liability document; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| liability ref | str | 12 |
| rate pct | dec | 7 |
| effective date | date | 8 |
| created by | str | 12 |
| expiry date | date | 8 |
| cargo class | code | 4 |
| status code | code | 3 |
| container count | int | 5 |
| insured name | str | 60 |
| remarks | str | 120 |
| tax amount | dec | 13 |
| peril code | code | 4 |

Owner: Reinsurance team.

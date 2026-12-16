# Levant2Hull Warranty

The nightly batch picks up open levant2hull warranty records and carries them into the bordereau extract.
Underwriting authority limits apply to the levant2hull warranty; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| warranty no | str | 12 |
| hull ref | str | 12 |
| container count | int | 5 |
| insured name | str | 60 |
| sum insured | dec | 15 |
| cargo class | code | 4 |
| reserve amount | dec | 15 |
| expiry date | date | 8 |
| line count | int | 5 |
| country code | code | 2 |
| created by | str | 12 |

Owner: Reinsurance team.

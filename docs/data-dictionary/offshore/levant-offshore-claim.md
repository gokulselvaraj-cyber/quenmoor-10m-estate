# Levant Offshore Claim

Underwriting authority limits apply to the levant offshore claim; amounts above the limit go to a referral queue.
The nightly batch picks up open levant offshore claim records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| offshore ref | str | 10 |
| tax amount | dec | 13 |
| effective date | date | 8 |
| peril code | code | 4 |
| line count | int | 5 |
| country code | code | 2 |
| container count | int | 5 |
| treaty ref | str | 12 |
| settlement date | date | 8 |
| approved flag | bool | 1 |
| cargo class | code | 4 |
| insured name | str | 60 |
| voyage ref | str | 16 |

Owner: Claims team.

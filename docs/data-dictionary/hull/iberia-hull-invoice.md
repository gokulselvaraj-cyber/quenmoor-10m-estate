# Iberia Hull Invoice

Underwriting authority limits apply to the iberia hull invoice; amounts above the limit go to a referral queue.
The nightly batch picks up open iberia hull invoice records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| hull ref | str | 12 |
| country code | code | 2 |
| tax amount | dec | 13 |
| cancelled flag | bool | 1 |
| remarks | str | 120 |
| effective date | date | 8 |
| expiry date | date | 8 |
| insured name | str | 60 |
| peril code | code | 4 |

Owner: Claims team.
